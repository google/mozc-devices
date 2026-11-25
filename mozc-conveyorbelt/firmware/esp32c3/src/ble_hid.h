// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.

#ifndef _BLE_HID_H_
#define _BLE_HID_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "esp_bt.h"

// =============================================================================
// BLE RF Configuration
// =============================================================================
// BLE TX Power Level:
// Adjust this to balance peak current and RF range.
//   ESP_PWR_LVL_N24: -24 dBm (minimum power, very short range)
//   ESP_PWR_LVL_N18: -18 dBm
//   ESP_PWR_LVL_N15: -15 dBm
//   ESP_PWR_LVL_N12: -12 dBm (tested: good candidate for low power ~1m)
//   ESP_PWR_LVL_N9 :  -9 dBm
//   ESP_PWR_LVL_N6 :  -6 dBm
//   ESP_PWR_LVL_N3 :  -3 dBm
//   ESP_PWR_LVL_N0 :   0 dBm (standard BLE output)
//   ESP_PWR_LVL_P3 :  +3 dBm (ESP-IDF default)
//   ESP_PWR_LVL_P6 :  +6 dBm
//   ESP_PWR_LVL_P9 :  +9 dBm (maximum power)
#define BLE_TX_POWER_LEVEL      ESP_PWR_LVL_N24

// =============================================================================
// BLE Device Information & GAP Configuration
// =============================================================================
#define BLE_DEVICE_NAME         "Gboard Conveyorbelt"
#define BLE_MANUFACTURER_NAME   "Gboard DIY team"
#define BLE_MODEL_NUMBER        "Conveyorbelt-ESP32C3-1"
#define BLE_APPEARANCE          0x03c1  // 0x03c1 = HID Keyboard

// =============================================================================
// BLE Security Configuration
// =============================================================================
#define BLE_PASSKEY             600619

// =============================================================================
// BLE Advertising Configuration (in milliseconds)
// =============================================================================
#define BLE_ADV_INTERVAL_MIN_MS 100     // 100ms
#define BLE_ADV_INTERVAL_MAX_MS 100     // 100ms

// =============================================================================
// PnP ID (Device Information Service 0x2A50)
// =============================================================================
#define BLE_PNP_VID_SOURCE      0x01    // 0x01 = USB Implementer's Forum
#define BLE_PNP_VID             0xffff
#define BLE_PNP_PID             0x0001
#define BLE_PNP_VERSION         0x0100

// =============================================================================
// HID Protocol Configuration
// =============================================================================
#define HID_REPORT_LEN          8

// Initializes NimBLE and ESP-HID peripheral.
void ble_hid_init(void);

// Checks if a BLE host is connected and notifications are enabled.
bool ble_hid_is_connected(void);

// Sends an 8-byte HID keyboard report.
bool ble_hid_send_report(const uint8_t* report, size_t len);

#endif  // _BLE_HID_H_
