// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.

#include "ble_hid.h"

#include <bluefruit.h>
#include "led.h"
#include "log.h"

static const char* TAG = "ble_hid";

static BLEDis bledis;
static BLEHidAdafruit blehid;

static bool s_is_secured = false;
static bool s_pairing_failed = false;

static void connect_callback(uint16_t conn_handle) {
  s_is_secured = false;
  s_pairing_failed = false;
  BLEConnection* conn = Bluefruit.Connection(conn_handle);
  if (conn) {
    ble_gap_addr_t addr = conn->getPeerAddr();
    ESP_LOGI(TAG, "Connected to peer: %02x:%02x:%02x:%02x:%02x:%02x (handle=%d)",
             addr.addr[5], addr.addr[4], addr.addr[3],
             addr.addr[2], addr.addr[1], addr.addr[0],
             conn_handle);

    // Apple Accessory Design Guidelines (BAD R20 sec. 35.4):
    // HID accessories must send Security Request so the central initiates pairing.
    bool ok = conn->requestPairing();
    ESP_LOGI(TAG, "Initiated security request: %s", ok ? "SUCCESS" : "FAILED");
  } else {
    ESP_LOGI(TAG, "Connected (handle=%d)", conn_handle);
  }
}

static void disconnect_callback(uint16_t conn_handle, uint8_t reason) {
  // If disconnected before securing connection or due to pairing/link error, show RED for 0.3s
  if (!s_is_secured || s_pairing_failed ||
      (reason != 0x00 && reason != 0x13)) {
    ESP_LOGW(TAG, "Disconnected with error (reason=0x%02x, secured=%d), showing RED for 300ms...",
             reason, s_is_secured);
    led_show_error(300);
  }
  s_is_secured = false;
  s_pairing_failed = false;

  led_set_state(LED_STATE_ADVERTISING);
  ESP_LOGI(TAG, "Disconnected (reason=0x%02x), restarting advertising", reason);
}


static void pairing_complete_callback(uint16_t conn_handle, uint8_t auth_status) {
  ESP_LOGI(TAG, "Pairing complete: status=0x%02x (%d)", auth_status, auth_status);
  if (auth_status != 0) {
    s_pairing_failed = true;
    ESP_LOGE(TAG, "Pairing failed (status=0x%02x), deleting stale bond key...", auth_status);
    BLEConnection* conn = Bluefruit.Connection(conn_handle);
    if (conn) {
      conn->removeBondKey();
    }
    Bluefruit.Periph.clearBonds();
    led_show_error(300);
  } else {
    s_is_secured = true;
  }
}

static void connection_secured_callback(uint16_t conn_handle) {
  s_is_secured = true;
  led_set_state(LED_STATE_CONNECTED);
  ESP_LOGI(TAG, "Connection secured: handle=%d", conn_handle);
}

static void ble_evt_handler(ble_evt_t* evt) {
  uint16_t evt_id = evt->header.evt_id;
  ble_gap_evt_t const* gap_evt = &evt->evt.gap_evt;

  switch (evt_id) {
    case BLE_GAP_EVT_CONNECTED:
      ESP_LOGI(TAG, "SD_EVT: CONNECTED (handle=%d)", gap_evt->conn_handle);
      break;

    case BLE_GAP_EVT_DISCONNECTED:
      ESP_LOGI(TAG, "SD_EVT: DISCONNECTED (reason=0x%02x)",
               gap_evt->params.disconnected.reason);
      break;

    case BLE_GAP_EVT_CONN_PARAM_UPDATE:
      ESP_LOGI(TAG, "SD_EVT: CONN_PARAM_UPDATE (intvl=%d, latency=%d, timeout=%d)",
               gap_evt->params.conn_param_update.conn_params.max_conn_interval,
               gap_evt->params.conn_param_update.conn_params.slave_latency,
               gap_evt->params.conn_param_update.conn_params.conn_sup_timeout);
      break;

    case BLE_GAP_EVT_SEC_PARAMS_REQUEST: {
      ble_gap_sec_params_t const* p = &gap_evt->params.sec_params_request.peer_params;
      ESP_LOGI(TAG, "SD_EVT: SEC_PARAMS_REQUEST from peer: bond=%d, mitm=%d, lesc=%d, io_caps=%d, min_key=%d, max_key=%d",
               p->bond, p->mitm, p->lesc, p->io_caps, p->min_key_size, p->max_key_size);
      break;
    }

    case BLE_GAP_EVT_SEC_INFO_REQUEST: {
      ble_gap_evt_sec_info_request_t const* p = &gap_evt->params.sec_info_request;
      ESP_LOGI(TAG, "SD_EVT: SEC_INFO_REQUEST: ediv=0x%04x, enc_info=%d, id_info=%d, sign_info=%d",
               p->master_id.ediv, p->enc_info, p->id_info, p->sign_info);
      break;
    }

    case BLE_GAP_EVT_PASSKEY_DISPLAY: {
      ble_gap_evt_passkey_display_t const* p = &gap_evt->params.passkey_display;
      ESP_LOGI(TAG, "SD_EVT: PASSKEY_DISPLAY: passkey=%.6s, match_request=%d",
               p->passkey, p->match_request);
      break;
    }

    case BLE_GAP_EVT_KEY_PRESSED:
      ESP_LOGI(TAG, "SD_EVT: KEY_PRESSED (action=%d)",
               gap_evt->params.key_pressed.kp_not);
      break;

    case BLE_GAP_EVT_AUTH_KEY_REQUEST:
      ESP_LOGI(TAG, "SD_EVT: AUTH_KEY_REQUEST (key_type=%d)",
               gap_evt->params.auth_key_request.key_type);
      break;

    case BLE_GAP_EVT_LESC_DHKEY_REQUEST:
      ESP_LOGI(TAG, "SD_EVT: LESC_DHKEY_REQUEST (oobd_req=%d)",
               gap_evt->params.lesc_dhkey_request.oobd_req);
      break;

    case BLE_GAP_EVT_AUTH_STATUS: {
      ble_gap_evt_auth_status_t const* p = &gap_evt->params.auth_status;
      ESP_LOGI(TAG, "SD_EVT: AUTH_STATUS: status=0x%02x (%d), error_src=%d, bonded=%d",
               p->auth_status, p->auth_status, p->error_src, p->bonded);
      break;
    }

    case BLE_GAP_EVT_CONN_SEC_UPDATE: {
      ble_gap_conn_sec_t const* p = &gap_evt->params.conn_sec_update.conn_sec;
      ESP_LOGI(TAG, "SD_EVT: CONN_SEC_UPDATE: mode=%d, level=%d, enc_size=%d",
               p->sec_mode.sm, p->sec_mode.lv, p->encr_key_size);
      break;
    }

    case BLE_GAP_EVT_TIMEOUT:
      ESP_LOGW(TAG, "SD_EVT: TIMEOUT (src=%d)", gap_evt->params.timeout.src);
      break;

    case BLE_GAP_EVT_SEC_REQUEST: {
      ble_gap_evt_sec_request_t const* p = &gap_evt->params.sec_request;
      ESP_LOGI(TAG, "SD_EVT: SEC_REQUEST from peer: bond=%d, mitm=%d, lesc=%d, keypress=%d",
               p->bond, p->mitm, p->lesc, p->keypress);
      break;
    }

    default:
      break;
  }
}

void ble_hid_init(void) {
  ESP_LOGI(TAG, "Initializing Native Bluefruit BLE HID Keyboard...");

  // Initialize Bluefruit
  Bluefruit.begin();
  Bluefruit.setTxPower(BLE_TX_POWER_DBM);
  Bluefruit.setName(BLE_DEVICE_NAME);

  // Hook low-level SoftDevice event dispatcher for complete GAP/SMP logging
  Bluefruit.setEventCallback(ble_evt_handler);

  // Disable Bluefruit built-in LED blinker to avoid conflicting with our LED module
  Bluefruit.autoConnLed(false);

  // Print existing stored bonds for debug
  ESP_LOGI(TAG, "--- Stored bonded devices in InternalFS ---");
  bond_print_list(BLE_GAP_ROLE_PERIPH);
  ESP_LOGI(TAG, "------------------------------------------");

  // Set connection callbacks
  Bluefruit.Periph.setConnectCallback(connect_callback);
  Bluefruit.Periph.setDisconnectCallback(disconnect_callback);

  // Configure Security: Standard Just Works pairing (LESC + Bonding)
  Bluefruit.Security.setIOCaps(false, false, false); // No I/O -> Just Works
  Bluefruit.Security.setMITM(false);
  Bluefruit.Security.setPairCompleteCallback(pairing_complete_callback);
  Bluefruit.Security.setSecuredCallback(connection_secured_callback);

  // Configure Device Information Service
  bledis.setManufacturer(BLE_MANUFACTURER_NAME);
  bledis.setModel(BLE_MODEL_NUMBER);
  bledis.begin();

  // Configure BLE HID (Keyboard)
  blehid.begin();
}

void ble_hid_start_advertising(void) {
  // 1. Primary Advertising Packet (fits within 31 bytes):
  //    - Flags (3 bytes)
  //    - TxPower (3 bytes)
  //    - Appearance (4 bytes: 0x03c1 = HID Keyboard)
  //    - HID Service UUID (4 bytes: 0x1812)
  //    Total = 14 bytes (< 31 bytes limit)
  Bluefruit.Advertising.clearData();
  Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
  Bluefruit.Advertising.addTxPower();
  Bluefruit.Advertising.addAppearance(BLE_APPEARANCE_HID_KEYBOARD);
  Bluefruit.Advertising.addService(blehid);

  // 2. Scan Response Packet (Complete Local Name):
  //    "Gboard Conveyorbelt" (19 chars + 2 bytes header = 21 bytes < 31 bytes limit)
  Bluefruit.ScanResponse.clearData();
  Bluefruit.ScanResponse.addName();

  Bluefruit.Advertising.restartOnDisconnect(true);
  Bluefruit.Advertising.setInterval(160, 160); // 100ms units (160 * 0.625ms = 100ms)
  Bluefruit.Advertising.setFastTimeout(30);
  Bluefruit.Advertising.start(0); // 0 = Don't stop advertising

  led_set_state(LED_STATE_ADVERTISING);
  ESP_LOGI(TAG, "Advertising started: \"%s\" (Primary: %d bytes, ScanRsp: %d bytes)",
           BLE_DEVICE_NAME,
           Bluefruit.Advertising.count(),
           Bluefruit.ScanResponse.count());
}

bool ble_hid_is_connected(void) {
  return Bluefruit.connected();
}

bool ble_hid_send_report(const uint8_t* report, size_t len) {
  if (!Bluefruit.connected() || len < 8) {
    return false;
  }
  uint8_t keycodes[6];
  for (int i = 0; i < 6; ++i) {
    keycodes[i] = report[2 + i];
  }
  return blehid.keyboardReport(report[0], keycodes);
}

void ble_hid_clear_bonds(void) {
  ESP_LOGI(TAG, "Clearing stored BLE bonds from InternalFS...");
  Bluefruit.Periph.clearBonds();
}
