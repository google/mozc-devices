// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.

#ifndef _BLE_HID_H_
#define _BLE_HID_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// =============================================================================
// BLE Device Information & GAP Configuration
// =============================================================================
#define BLE_DEVICE_NAME         "Gboard Conveyorbelt"
#define BLE_MANUFACTURER_NAME   "Gboard DIY team"
#define BLE_MODEL_NUMBER        "Conveyorbelt-nRF52840-1"


// =============================================================================
// BLE RF Configuration
// =============================================================================
// nRF52840 TX power options: -40, -20, -16, -12, -8, -4, 0, +2, +3, +4, +8 dBm
// Default: 0 dBm (consumes only ~4.8mA peak!)
#define BLE_TX_POWER_DBM        0

// =============================================================================
// HID Protocol Configuration
// =============================================================================
#define HID_REPORT_LEN          8

// Initializes Bluefruit BLE stack and HID keyboard peripheral.
void ble_hid_init(void);

// Starts BLE advertising.
void ble_hid_start_advertising(void);

// Checks if a BLE host is connected.
bool ble_hid_is_connected(void);

// Sends an 8-byte HID keyboard report.
bool ble_hid_send_report(const uint8_t* report, size_t len);

// Clears all stored BLE bonding keys.
void ble_hid_clear_bonds(void);

#ifdef __cplusplus
}
#endif

#endif  // _BLE_HID_H_
