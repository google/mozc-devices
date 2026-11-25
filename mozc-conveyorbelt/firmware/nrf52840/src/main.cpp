// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.

#include <Arduino.h>
#include <string.h>

#include "ble_hid.h"
#include "led.h"
#include "log.h"
#include "switches.h"

static const char* TAG = "mozc";

// =============================================================================
// Application & Testing Configuration
// =============================================================================
#define TEST_BUTTON_PIN           D0          // Test pin with internal pull-up (pull to GND for 'a')
#define KEYBOARD_POLL_INTERVAL_MS 10          // Polling interval in ms (100Hz)
#define BOOT_RED_LED_HOLD_MS      500         // Keep Red LED for ~0.5s before advertising

static uint8_t s_last_report[HID_REPORT_LEN] = {0};
static int s_last_test_btn_level = -1;
static uint32_t s_loop_count = 0;

void setup() {
  // 1. Immediately turn on RED LED on power-up
  led_init();

  Serial.begin(115200);

  // Initialize test button
  pinMode(TEST_BUTTON_PIN, INPUT_PULLUP);

  // Initialize switches (74HC166 shift registers)
  switches_init();

  // Initialize BLE HID Keyboard & Bluefruit stack (mounts InternalFS)
  ble_hid_init();

  // If test button is held at boot, clear BLE bonds with fast red blinking
  if (digitalRead(TEST_BUTTON_PIN) == LOW) {
    led_set_state(LED_STATE_BOND_CLEAR);
    for (int i = 0; i < 15; i++) {
      led_update();
      delay(100);
    }
    ESP_LOGW(TAG, ">>> TEST button held at startup! Clearing all BLE bonding keys... <<<");
    ble_hid_clear_bonds();
  }

  // Hold RED LED for ~0.5s before starting advertising
  uint32_t start_ms = millis();
  while (millis() - start_ms < BOOT_RED_LED_HOLD_MS) {
    delay(10);
  }

  ESP_LOGI(TAG, "====================================");
  ESP_LOGI(TAG, "Booting mozc for XIAO nRF52840...");
  ESP_LOGI(TAG, "====================================");

  // Start BLE advertising (switches LED to blinking Blue)
  ble_hid_start_advertising();

  ESP_LOGI(TAG, "Switches task started (monitoring TEST pin on D0)...");
}

void loop() {
  int test_btn_level = digitalRead(TEST_BUTTON_PIN);

  // Log TEST pin state transitions immediately
  if (test_btn_level != s_last_test_btn_level) {
    s_last_test_btn_level = test_btn_level;
    ESP_LOGI(TAG, ">>> TEST Pin: %s (D0=%d) <<<",
             (test_btn_level == LOW) ? "PRESSED" : "RELEASED", test_btn_level);
  }

  uint8_t report[HID_REPORT_LEN] = {0};
  switches_poll(report, sizeof(report));

  // If key matrix / shift register is not yet connected, switches_poll will
  // read all 1s due to pull-up and fill with KEY_ERROR_ROLLOVER (0x01).
  // Suppress rollover spam while keys are disconnected.
  if (report[2] == 0x01 && report[3] == 0x01) {
    memset(report, 0, sizeof(report));
  }

  // Test feature: TEST pin (D0, active LOW) injects 'a' (0x04)
  if (test_btn_level == LOW) {
    report[2] = 0x04;  // 'a'
  }

  bool changed = false;
  for (int i = 0; i < HID_REPORT_LEN; ++i) {
    if (report[i] != s_last_report[i]) {
      changed = true;
      break;
    }
  }

  if (changed) {
    memcpy(s_last_report, report, sizeof(report));
    ESP_LOGI(TAG, "Report: mod=%02x keys=[%02x %02x %02x %02x %02x %02x]",
             report[0], report[2], report[3], report[4], report[5], report[6],
             report[7]);

    // Flash LED on key press (when any key or modifier is active)
    if (report[0] != 0 || report[2] != 0) {
      led_trigger_key_flash();
    }

    if (ble_hid_is_connected()) {
      bool ok = ble_hid_send_report(report, sizeof(report));
      ESP_LOGI(TAG, "ble_hid_send_report: %s", ok ? "SUCCESS" : "FAILED");
    } else {
      ESP_LOGW(TAG, "Report changed but BLE is NOT connected");
    }
  }

  // Periodic LED update (handles blinking and flashing)
  led_update();

  // Print a heartbeat every ~3 seconds (300 * 10ms)
  if (++s_loop_count >= 300) {
    s_loop_count = 0;
    ESP_LOGI(TAG, "Heartbeat: switches running (BLE %s)",
             ble_hid_is_connected() ? "connected" : "advertising");
  }

  delay(KEYBOARD_POLL_INTERVAL_MS);
}
