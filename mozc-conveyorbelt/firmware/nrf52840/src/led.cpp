// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.

#include "led.h"

#include <Arduino.h>

static led_state_t s_state = LED_STATE_BOOT;
static uint32_t s_flash_end_ms = 0;

void led_set_rgb(bool r, bool g, bool b) {
  // XIAO nRF52840 RGB LED is Active LOW: LOW = ON, HIGH = OFF
  digitalWrite(LED_RED,   r ? LOW : HIGH);
  digitalWrite(LED_GREEN, g ? LOW : HIGH);
  digitalWrite(LED_BLUE,  b ? LOW : HIGH);
}

void led_init(void) {
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);

  // Immediately turn on RED LED on boot
  led_set_rgb(true, false, false);
  s_state = LED_STATE_BOOT;
}

void led_set_state(led_state_t state) {
  s_state = state;
}

led_state_t led_get_state(void) {
  return s_state;
}

void led_trigger_key_flash(void) {
  s_flash_end_ms = millis() + 60; // 60ms flash
}

void led_show_error(uint32_t duration_ms) {
  led_set_rgb(true, false, false); // Solid Red
  delay(duration_ms);
}

void led_update(void) {
  uint32_t now = millis();

  // If key flash is active, show flash color
  if (now < s_flash_end_ms) {
    if (s_state == LED_STATE_CONNECTED) {
      // While connected (Green), key press flashes Yellow (Red + Green) or Red
      led_set_rgb(true, true, false); // Yellow flash
    } else {
      led_set_rgb(true, false, false); // Red flash
    }
    return;
  }

  switch (s_state) {
    case LED_STATE_BOOT:
      // Solid Red
      led_set_rgb(true, false, false);
      break;

    case LED_STATE_ADVERTISING: {
      // Blinking Blue (500ms ON / 500ms OFF)
      bool blue_on = (now % 1000) < 500;
      led_set_rgb(false, false, blue_on);
      break;
    }

    case LED_STATE_CONNECTED:
      // Solid Green
      led_set_rgb(false, true, false);
      break;

    case LED_STATE_BOND_CLEAR: {
      // Fast Blinking Red (100ms ON / 100ms OFF)
      bool red_on = (now % 200) < 100;
      led_set_rgb(red_on, false, false);
      break;
    }
  }
}
