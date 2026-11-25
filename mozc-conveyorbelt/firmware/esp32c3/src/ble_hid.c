// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.

#include "ble_hid.h"

#include <inttypes.h>
#include <string.h>
#include "esp_bt.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "host/ble_gap.h"
#include "host/ble_gatt.h"
#include "host/ble_hs.h"
#include "host/ble_hs_adv.h"
#include "host/ble_sm.h"
#include "host/util/util.h"
#include "nimble/ble.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"

// Forward declaration for NimBLE NVS store initialization
void ble_store_config_init(void);

static const char* TAG = "ble_hid";


static uint8_t s_own_addr_type = 0;
static bool s_connected = false;
static uint16_t s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
static uint16_t s_report_val_handle = 0;
static uint8_t s_last_report[HID_REPORT_LEN] = {0};
static uint8_t s_protocol_mode = 1;  // 1 = Report Protocol Mode

// Standard HID Boot Keyboard Report Map (Input only; no LED output report).
// Exactly identical to CH559 firmware implementation.
static const uint8_t HID_REPORT_MAP[] = {
    0x05, 0x01,  // usage page (desktop)
    0x09, 0x06,  // usage (keyboard)
    0xa1, 0x01,  // collection (application)
    0x05, 0x07,  // usage page (key codes)
    0x19, 0xe0,  // usage minimum (224 / left control)
    0x29, 0xe7,  // usage maximum (231 / right gui)
    0x15, 0x00,  // logical minimum (0)
    0x25, 0x01,  // logical maximum (1)
    0x75, 0x01,  // report size (1)
    0x95, 0x08,  // report count (8)
    0x81, 0x02,  // input (modifiers byte)
    0x95, 0x01,  // report count (1)
    0x75, 0x08,  // report size (8)
    0x81, 0x03,  // input constant (reserved byte)
    0x95, 0x06,  // report count (6)
    0x75, 0x08,  // report size (8)
    0x15, 0x00,  // logical minimum (0)
    0x25, 0x65,  // logical maximum (101)
    0x05, 0x07,  // usage page (key codes)
    0x19, 0x00,  // usage minimum (0)
    0x29, 0x65,  // usage maximum (101)
    0x81, 0x00,  // input (key array)
    0xc0,        // end collection
};

// HID Information: bcdHID (0x0111), bCountryCode (0x00), Flags (0x03 = RemoteWake | NormallyConnectable)
static const uint8_t HID_INFO[] = {0x11, 0x01, 0x00, 0x03};

// Report Reference: Report ID = 0, Report Type = 1 (Input Report)
static const uint8_t REPORT_REF[] = {0x00, 0x01};

// PnP ID: Vendor ID Source, VID, PID, Version
static const uint8_t PNP_ID[] = {
    BLE_PNP_VID_SOURCE,
    BLE_PNP_VID & 0xff,
    BLE_PNP_VID >> 8,
    BLE_PNP_PID & 0xff,
    BLE_PNP_PID >> 8,
    BLE_PNP_VERSION & 0xff,
    BLE_PNP_VERSION >> 8,
};

static int gatt_access_dis(uint16_t conn_handle, uint16_t attr_handle,
                           struct ble_gatt_access_ctxt* ctxt, void* arg) {
  uint16_t uuid = ble_uuid_u16(ctxt->chr->uuid);
  switch (uuid) {
    case 0x2a29: {  // Manufacturer Name
      return os_mbuf_append(ctxt->om, BLE_MANUFACTURER_NAME,
                            strlen(BLE_MANUFACTURER_NAME));
    }
    case 0x2a24: {  // Model Number
      return os_mbuf_append(ctxt->om, BLE_MODEL_NUMBER,
                            strlen(BLE_MODEL_NUMBER));
    }
    case 0x2a50: {  // PnP ID
      return os_mbuf_append(ctxt->om, PNP_ID, sizeof(PNP_ID));
    }
    default:
      return BLE_ATT_ERR_UNLIKELY;
  }
}


static int gatt_access_hid(uint16_t conn_handle, uint16_t attr_handle,
                           struct ble_gatt_access_ctxt* ctxt, void* arg) {
  uint16_t uuid = ble_uuid_u16(ctxt->chr->uuid);
  switch (uuid) {
    case 0x2a4a:  // HID Information
      return os_mbuf_append(ctxt->om, HID_INFO, sizeof(HID_INFO));

    case 0x2a4b:  // Report Map
      return os_mbuf_append(ctxt->om, HID_REPORT_MAP, sizeof(HID_REPORT_MAP));

    case 0x2a4c:  // HID Control Point (Write without response)
      return 0;

    case 0x2a4e:  // Protocol Mode
      if (ctxt->op == BLE_GATT_ACCESS_OP_READ_CHR) {
        return os_mbuf_append(ctxt->om, &s_protocol_mode, sizeof(s_protocol_mode));
      } else if (ctxt->op == BLE_GATT_ACCESS_OP_WRITE_CHR) {
        if (OS_MBUF_PKTLEN(ctxt->om) > 0) {
          s_protocol_mode = ctxt->om->om_data[0];
        }
        return 0;
      }
      return BLE_ATT_ERR_UNLIKELY;

    case 0x2a4d:  // Report (Input)
      if (ctxt->op == BLE_GATT_ACCESS_OP_READ_CHR) {
        return os_mbuf_append(ctxt->om, s_last_report, sizeof(s_last_report));
      }
      return 0;

    default:
      return BLE_ATT_ERR_UNLIKELY;
  }
}

static int gatt_access_report_dsc(uint16_t conn_handle, uint16_t attr_handle,
                                  struct ble_gatt_access_ctxt* ctxt, void* arg) {
  return os_mbuf_append(ctxt->om, REPORT_REF, sizeof(REPORT_REF));
}

static const struct ble_gatt_svc_def s_gatt_svcs[] = {
    // 1. Device Information Service (0x180A)
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = BLE_UUID16_DECLARE(0x180a),
        .characteristics =
            (struct ble_gatt_chr_def[]){
                {
                    .uuid = BLE_UUID16_DECLARE(0x2a29),  // Manufacturer
                    .access_cb = gatt_access_dis,
                    .flags = BLE_GATT_CHR_F_READ,
                },
                {
                    .uuid = BLE_UUID16_DECLARE(0x2a24),  // Model
                    .access_cb = gatt_access_dis,
                    .flags = BLE_GATT_CHR_F_READ,
                },
                {
                    .uuid = BLE_UUID16_DECLARE(0x2a50),  // PnP ID
                    .access_cb = gatt_access_dis,
                    .flags = BLE_GATT_CHR_F_READ,
                },
                {0},
            },
    },

    // 2. Human Interface Device Service (0x1812)
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = BLE_UUID16_DECLARE(0x1812),
        .characteristics =
            (struct ble_gatt_chr_def[]){
                {
                    .uuid = BLE_UUID16_DECLARE(0x2a4a),  // HID Information
                    .access_cb = gatt_access_hid,
                    .flags = BLE_GATT_CHR_F_READ,
                },
                {
                    .uuid = BLE_UUID16_DECLARE(0x2a4b),  // Report Map
                    .access_cb = gatt_access_hid,
                    .flags = BLE_GATT_CHR_F_READ,
                },
                {
                    .uuid = BLE_UUID16_DECLARE(0x2a4c),  // HID Control Point
                    .access_cb = gatt_access_hid,
                    .flags = BLE_GATT_CHR_F_WRITE_NO_RSP,
                },
                {
                    .uuid = BLE_UUID16_DECLARE(0x2a4e),  // Protocol Mode
                    .access_cb = gatt_access_hid,
                    .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_WRITE_NO_RSP,
                },
                {
                    .uuid = BLE_UUID16_DECLARE(0x2a4d),  // Report (Input)
                    .access_cb = gatt_access_hid,
                    .val_handle = &s_report_val_handle,
                    .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_READ_ENC |
                             BLE_GATT_CHR_F_NOTIFY,
                    .descriptors =
                        (struct ble_gatt_dsc_def[]){
                            {
                                .uuid = BLE_UUID16_DECLARE(0x2908),  // Report Reference
                                .att_flags = BLE_ATT_F_READ | BLE_ATT_F_READ_ENC,
                                .access_cb = gatt_access_report_dsc,
                            },
                            {0},
                        },
                },
                {0},
            },
    },

    {0},  // Terminate list of services
};

static int ble_gap_event(struct ble_gap_event* event, void* arg);

static void ble_hid_advertise(void) {
  struct ble_gap_adv_params adv_params;
  struct ble_hs_adv_fields fields;
  struct ble_hs_adv_fields rsp_fields;
  int rc;

  // 1. Primary Advertising Packet: Flags, Appearance, 16-bit Service UUIDs (HID)
  memset(&fields, 0, sizeof(fields));
  fields.flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP;
  fields.appearance = BLE_APPEARANCE;
  fields.appearance_is_present = 1;

  static ble_uuid16_t adv_uuids[] = {
      BLE_UUID16_INIT(0x1812),  // HID Service
  };
  fields.uuids16 = adv_uuids;
  fields.num_uuids16 = 1;
  fields.uuids16_is_complete = 1;

  rc = ble_gap_adv_set_fields(&fields);
  if (rc != 0) {
    ESP_LOGE(TAG, "Failed to set adv fields: rc=%d", rc);
    return;
  }

  // 2. Scan Response Packet: Complete Local Name
  memset(&rsp_fields, 0, sizeof(rsp_fields));
  rsp_fields.name = (uint8_t*)BLE_DEVICE_NAME;
  rsp_fields.name_len = strlen(BLE_DEVICE_NAME);
  rsp_fields.name_is_complete = 1;

  rc = ble_gap_adv_rsp_set_fields(&rsp_fields);
  if (rc != 0) {
    ESP_LOGE(TAG, "Failed to set scan rsp fields: rc=%d", rc);
    return;
  }

  // 3. Start advertising
  memset(&adv_params, 0, sizeof(adv_params));
  adv_params.conn_mode = BLE_GAP_CONN_MODE_UND;
  adv_params.disc_mode = BLE_GAP_DISC_MODE_GEN;
  adv_params.itvl_min = (BLE_ADV_INTERVAL_MIN_MS * 1000) / 625;
  adv_params.itvl_max = (BLE_ADV_INTERVAL_MAX_MS * 1000) / 625;
  adv_params.channel_map = 0x07;  // Channels 37, 38, 39

  rc = ble_gap_adv_start(s_own_addr_type, NULL, BLE_HS_FOREVER, &adv_params,
                         ble_gap_event, NULL);
  if (rc != 0) {
    ESP_LOGE(TAG, "Failed to start advertising: rc=%d", rc);
    return;
  }
  ESP_LOGI(TAG, "Advertising started: \"%s\"", BLE_DEVICE_NAME);
}

static int ble_gap_event(struct ble_gap_event* event, void* arg) {
  switch (event->type) {
    case BLE_GAP_EVENT_CONNECT: {
      struct ble_gap_conn_desc desc;
      if (ble_gap_conn_find(event->connect.conn_handle, &desc) == 0) {
        ESP_LOGI(TAG, "Connected to peer: %02x:%02x:%02x:%02x:%02x:%02x (status=%d, handle=%d)",
                 desc.peer_id_addr.val[5], desc.peer_id_addr.val[4],
                 desc.peer_id_addr.val[3], desc.peer_id_addr.val[2],
                 desc.peer_id_addr.val[1], desc.peer_id_addr.val[0],
                 event->connect.status, event->connect.conn_handle);
      } else {
        ESP_LOGI(TAG, "Connected (status=%d, handle=%d)", event->connect.status,
                 event->connect.conn_handle);
      }
      if (event->connect.status == 0) {
        s_connected = true;
        s_conn_handle = event->connect.conn_handle;

        // Apple Accessory Design Guidelines (BAD R20 sec. 35.4):
        // HID accessories must send Security Request so the central initiates pairing.
        int rc = ble_gap_security_initiate(event->connect.conn_handle);
        ESP_LOGI(TAG, "Initiated security request: rc=%d", rc);
      } else {
        ble_hid_advertise();
      }
      break;
    }

    case BLE_GAP_EVENT_DISCONNECT:
      ESP_LOGI(TAG, "Disconnected (reason=%d), restarting advertising",
               event->disconnect.reason);
      s_connected = false;
      s_conn_handle = BLE_HS_CONN_HANDLE_NONE;
      ble_hid_advertise();
      break;

    case BLE_GAP_EVENT_ADV_COMPLETE:
      ESP_LOGI(TAG, "Adv complete; restarting...");
      ble_hid_advertise();
      break;

    case BLE_GAP_EVENT_ENC_CHANGE:
      ESP_LOGI(TAG, "Encryption change: status=%d", event->enc_change.status);
      break;

    case BLE_GAP_EVENT_PASSKEY_ACTION: {
      ESP_LOGI(TAG, "Passkey action=%d", event->passkey.params.action);
      struct ble_sm_io pkey = {0};
      if (event->passkey.params.action == BLE_SM_IOACT_NUMCMP) {
        pkey.action = event->passkey.params.action;
        pkey.numcmp_accept = 1;
        int rc = ble_sm_inject_io(event->passkey.conn_handle, &pkey);
        ESP_LOGI(TAG, "ble_sm_inject_io NUMCMP rc=%d", rc);
      } else if (event->passkey.params.action == BLE_SM_IOACT_DISP) {
        pkey.action = event->passkey.params.action;
        pkey.passkey = BLE_PASSKEY;
        ESP_LOGI(TAG, "Display passkey: %" PRIu32, pkey.passkey);
        int rc = ble_sm_inject_io(event->passkey.conn_handle, &pkey);
        ESP_LOGI(TAG, "ble_sm_inject_io DISP rc=%d", rc);
      }
      break;
    }

    case BLE_GAP_EVENT_SUBSCRIBE:
      ESP_LOGI(TAG, "Subscribe event: cur_notify=%d, attr_handle=%d",
               event->subscribe.cur_notify, event->subscribe.attr_handle);
      break;

    case BLE_GAP_EVENT_REPEAT_PAIRING: {
      ESP_LOGI(TAG, "Repeat pairing: deleting old bond");
      struct ble_gap_conn_desc desc;
      int rc = ble_gap_conn_find(event->repeat_pairing.conn_handle, &desc);
      if (rc == 0) {
        ble_store_util_delete_peer(&desc.peer_id_addr);
      }
      return BLE_GAP_REPEAT_PAIRING_RETRY;
    }

    default:
      ESP_LOGD(TAG, "GAP event: %d", event->type);
      break;
  }
  return 0;
}

static void ble_hid_on_sync(void) {
  int rc = ble_hs_util_ensure_addr(0);
  if (rc != 0) {
    ESP_LOGE(TAG, "Device does not have a valid address: %d", rc);
    return;
  }

  rc = ble_hs_id_infer_auto(0, &s_own_addr_type);
  if (rc != 0) {
    ESP_LOGE(TAG, "Failed to infer address type: %d", rc);
    return;
  }

  uint8_t addr_val[6] = {0};
  ble_hs_id_copy_addr(s_own_addr_type, addr_val, NULL);
  ESP_LOGI(TAG, "BLE Host synchronized: own_addr=%02x:%02x:%02x:%02x:%02x:%02x (type=%d)",
           addr_val[5], addr_val[4], addr_val[3],
           addr_val[2], addr_val[1], addr_val[0],
           s_own_addr_type);

  ESP_LOGI(TAG, "Starting HID advertising...");
  ble_hid_advertise();
}

static void ble_hid_host_task(void* param) {
  ESP_LOGI(TAG, "NimBLE host task started");
  nimble_port_run();
  nimble_port_freertos_deinit();
}

void ble_hid_init(void) {
  ESP_LOGI(TAG, "Initializing Native NimBLE HID Keyboard...");

  // 1. Initialize NimBLE port
  ESP_ERROR_CHECK(nimble_port_init());

  // Set minimum TX power (-24dBm on ESP32-C3) to minimize peak current consumption
  esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_DEFAULT, BLE_TX_POWER_LEVEL);
  esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_ADV, BLE_TX_POWER_LEVEL);

  // 2. Initialize GAP and GATT services
  ble_svc_gap_init();
  ble_svc_gatt_init();

  // 3. Set GAP device name and appearance
  ble_svc_gap_device_name_set(BLE_DEVICE_NAME);
  ble_svc_gap_device_appearance_set(BLE_APPEARANCE);

  // 4. Register custom HID and DIS GATT services
  int rc = ble_gatts_count_cfg(s_gatt_svcs);
  ESP_ERROR_CHECK(rc);
  rc = ble_gatts_add_svcs(s_gatt_svcs);
  ESP_ERROR_CHECK(rc);

  // 5. Configure Security Manager (SMP) for Passkey Entry matching CH559
  ble_hs_cfg.sm_io_cap = BLE_SM_IO_CAP_DISP_ONLY;
  ble_hs_cfg.sm_bonding = 1;
  ble_hs_cfg.sm_mitm = 1;
  ble_hs_cfg.sm_sc = 1;
  ble_hs_cfg.sm_our_key_dist =
      BLE_SM_PAIR_KEY_DIST_ENC | BLE_SM_PAIR_KEY_DIST_ID;
  ble_hs_cfg.sm_their_key_dist =
      BLE_SM_PAIR_KEY_DIST_ENC | BLE_SM_PAIR_KEY_DIST_ID;
  ble_hs_cfg.sync_cb = ble_hid_on_sync;

  // 6. Initialize bonding store (NVS persistence for pairing keys)
  ble_store_config_init();

  // 7. Start NimBLE FreeRTOS host thread
  nimble_port_freertos_init(ble_hid_host_task);
}

bool ble_hid_is_connected(void) {
  return s_connected && (s_conn_handle != BLE_HS_CONN_HANDLE_NONE);
}

bool ble_hid_send_report(const uint8_t* report, size_t len) {
  if (!s_connected || s_conn_handle == BLE_HS_CONN_HANDLE_NONE ||
      s_report_val_handle == 0) {
    return false;
  }

  memcpy(s_last_report, report, len < sizeof(s_last_report) ? len : sizeof(s_last_report));

  struct os_mbuf* om = ble_hs_mbuf_from_flat(report, len);
  if (!om) {
    return false;
  }

  int rc = ble_gatts_notify_custom(s_conn_handle, s_report_val_handle, om);
  return (rc == 0);
}
