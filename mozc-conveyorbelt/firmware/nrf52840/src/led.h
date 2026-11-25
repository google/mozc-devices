// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.

#ifndef MOZC_LED_H_
#define MOZC_LED_H_

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
  LED_STATE_BOOT,        // Solid Red (power-on)
  LED_STATE_ADVERTISING, // Blinking Blue (waiting for connection)
  LED_STATE_CONNECTED,   // Solid Green (BLE connected)
  LED_STATE_BOND_CLEAR,  // Fast Blinking Red (clearing bonds)
} led_state_t;

// Initializes LED pins and turns on RED LED immediately.
void led_init(void);

// Directly set RGB color (true = ON, false = OFF)
void led_set_rgb(bool r, bool g, bool b);

// Sets the high-level LED state.
void led_set_state(led_state_t state);

// Gets current LED state.
led_state_t led_get_state(void);

// Triggers a brief flash on key press.
void led_trigger_key_flash(void);

// Shows RED LED for the specified duration in ms (blocking delay).
void led_show_error(uint32_t duration_ms);

// Periodic update routine to be called in loop() (every ~10ms).
void led_update(void);

#ifdef __cplusplus
}
#endif

#endif  // MOZC_LED_H_
