// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.

#include <stdio.h>
#include <string.h>
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_pm.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs_flash.h"
#include "ble_hid.h"
#include "switches.h"

static const char* TAG = "mozc";

// =============================================================================
// Application & Testing Configuration
// =============================================================================
#define PIN_BOOT_BUTTON           GPIO_NUM_9  // On-board BOOT button on XIAO ESP32C3
#define KEYBOARD_POLL_INTERVAL_MS 10          // Polling interval in ms (100Hz)
#define USB_CDC_BOOT_WAIT_MS      2000        // Wait for USB-CDC enumeration on boot
static void switches_task(void* pvParameters) {
  uint8_t report[HID_REPORT_LEN];
  uint8_t last_report[HID_REPORT_LEN];
  memset(last_report, 0, sizeof(last_report));

  ESP_LOGI(TAG, "Switches task started (monitoring BOOT button on GPIO9)...");

  int last_boot_level = -1;
  uint32_t loop_count = 0;

  for (;;) {
    int boot_level = gpio_get_level(PIN_BOOT_BUTTON);

    // Log BOOT button state transitions immediately
    if (boot_level != last_boot_level) {
      last_boot_level = boot_level;
      ESP_LOGI(TAG, ">>> BOOT Button: %s (GPIO9=%d) <<<",
               (boot_level == 0) ? "PRESSED" : "RELEASED", boot_level);
    }

    switches_poll(report, HID_REPORT_LEN);

    // If key matrix / shift register is not yet connected, switches_poll will
    // read all 1s due to pull-up and fill with KEY_ERROR_ROLLOVER (0x01).
    // Suppress rollover spam while keys are disconnected.
    if (report[2] == 0x01 && report[3] == 0x01) {
      memset(report, 0, sizeof(report));
    }

    // Test feature: BOOT button (GPIO9, active LOW) injects 'a' (0x04)
    if (boot_level == 0) {
      report[2] = 0x04;  // 'a'
    }

    bool changed = false;
    for (int i = 0; i < HID_REPORT_LEN; ++i) {
      if (report[i] != last_report[i]) {
        changed = true;
        break;
      }
    }

    if (changed) {
      memcpy(last_report, report, HID_REPORT_LEN);
      ESP_LOGI(TAG, "Report: mod=%02x keys=[%02x %02x %02x %02x %02x %02x]",
               report[0], report[2], report[3], report[4], report[5], report[6],
               report[7]);

      if (ble_hid_is_connected()) {
        bool ok = ble_hid_send_report(report, HID_REPORT_LEN);
        ESP_LOGI(TAG, "ble_hid_send_report: %s", ok ? "SUCCESS" : "FAILED");
      } else {
        ESP_LOGW(TAG, "Report changed but BLE is NOT connected");
      }
    }

    // Print a heartbeat every ~3 seconds (300 * 10ms)
    if (++loop_count >= 300) {
      loop_count = 0;
      ESP_LOGI(TAG, "Heartbeat: switches running (BLE %s)",
               ble_hid_is_connected() ? "connected" : "advertising");
    }

    // Polling interval
    vTaskDelay(pdMS_TO_TICKS(KEYBOARD_POLL_INTERVAL_MS));
  }
}

void app_main(void) {
  // Wait for USB-CDC re-enumeration on macOS/PC after reset
  vTaskDelay(pdMS_TO_TICKS(USB_CDC_BOOT_WAIT_MS));

  ESP_LOGI(TAG, "====================================");
  ESP_LOGI(TAG, "Booting mozc for ESP32-C3...");
  ESP_LOGI(TAG, "====================================");

  // Initialize on-board BOOT button (GPIO9) as input with pullup
  gpio_config_t btn_conf = {
      .pin_bit_mask = (1ULL << PIN_BOOT_BUTTON),
      .mode = GPIO_MODE_INPUT,
      .pull_up_en = GPIO_PULLUP_ENABLE,
      .pull_down_en = GPIO_PULLDOWN_DISABLE,
      .intr_type = GPIO_INTR_DISABLE,
  };
  gpio_config(&btn_conf);

  // If BOOT button is held during reset/power-on, erase all stored BLE bonds
  if (gpio_get_level(PIN_BOOT_BUTTON) == 0) {
    ESP_LOGW(TAG, ">>> BOOT button held at startup! Clearing all BLE bonding keys... <<<");
    nvs_flash_erase();
  }

  // Initialize NVS (required for BLE bonding and Wi-Fi/BT calibration)
  esp_err_t ret = nvs_flash_init();
  if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
    ESP_ERROR_CHECK(nvs_flash_erase());
    ret = nvs_flash_init();
  }
  ESP_ERROR_CHECK(ret);

  // Initialize switches
  switches_init();

  // Initialize BLE HID Peripheral
  ble_hid_init();

  // Create keyboard polling task
  xTaskCreate(switches_task, "switches_task", 4096, NULL, 5, NULL);
}
