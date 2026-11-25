// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.

#include "switches.h"

#include <stdbool.h>
#include <stdint.h>
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "keymap.h"

static uint8_t switch_data[SHIFT_BYTES];

static inline void delay_us(uint32_t us) {
  esp_rom_delay_us(us);
}

// Reads 'bits' number of bits into 'buffer'.
static void shift_register_read(uint8_t* buffer, uint16_t bits) {
  uint16_t bytes = (bits + 7) / 8;
  for (uint16_t i = 0; i < bytes; ++i) {
    buffer[i] = 0;
  }

  // 74HC166 SYNCHRONOUS load:
  // Set S/L LOW and pulse SCLK to latch parallel data across all cascaded ICs.
  gpio_set_level(PIN_74HC166_SL, 0);    // S/L = LOW (Load mode)
  gpio_set_level(PIN_74HC166_SCLK, 0);  // SCLK = LOW
  delay_us(5);
  gpio_set_level(PIN_74HC166_SCLK, 1);  // Pulse SCLK rising edge to trigger synchronous load!
  delay_us(5);
  gpio_set_level(PIN_74HC166_SCLK, 0);
  gpio_set_level(PIN_74HC166_SL, 1);    // S/L = HIGH (Shift mode)
  delay_us(5);

  for (uint16_t i = 0; i < bits; ++i) {
    uint16_t byte_idx = i / 8;
    uint8_t bit_idx = 7 - (i % 8);

    if (gpio_get_level(PIN_74HC166_DATA)) {
      buffer[byte_idx] |= (1 << bit_idx);
    }

    // Shift to next bit on SCLK rising edge
    if (i < bits - 1) {
      gpio_set_level(PIN_74HC166_SCLK, 1);
      delay_us(1);
      gpio_set_level(PIN_74HC166_SCLK, 0);
      delay_us(1);
    }
  }
}

void switches_init(void) {
  gpio_config_t io_conf_in = {
      .pin_bit_mask = (1ULL << PIN_74HC166_DATA),
      .mode = GPIO_MODE_INPUT,
      .pull_up_en = GPIO_PULLUP_ENABLE,
      .pull_down_en = GPIO_PULLDOWN_DISABLE,
      .intr_type = GPIO_INTR_DISABLE,
  };
  gpio_config(&io_conf_in);

  gpio_config_t io_conf_out = {
      .pin_bit_mask = (1ULL << PIN_74HC166_SCLK) | (1ULL << PIN_74HC166_SL),
      .mode = GPIO_MODE_OUTPUT,
      .pull_up_en = GPIO_PULLUP_DISABLE,
      .pull_down_en = GPIO_PULLDOWN_DISABLE,
      .intr_type = GPIO_INTR_DISABLE,
  };
  gpio_config(&io_conf_out);

  gpio_set_level(PIN_74HC166_SCLK, 0);  // SCLK initial LOW
  gpio_set_level(PIN_74HC166_SL, 1);    // S/L initial HIGH
}

void switches_poll(uint8_t* report, uint8_t size) {
  if (size < 2) {
    return;
  }

  // Read cascaded shift registers
  shift_register_read(switch_data, SHIFT_BITS);

  uint8_t key_max = size - 2;
  uint8_t modifiers = 0;
  bool shift_needed = false;
  uint8_t key_count = 0;

  for (uint8_t i = 0; i < key_max; i++) {
    report[2 + i] = 0;
  }

  // Check if Fn key is active
  bool fn_active = (switch_data[FN_KEY_BYTE_INDEX] & FN_KEY_BIT_MASK) != 0;

  uint8_t idx = 0;
  for (uint8_t b = 0; b < SHIFT_BYTES; b++) {
    uint8_t byte_val = switch_data[b];
    for (uint8_t bit = 0; bit < 8; bit++, idx++) {
      if ((byte_val & (0x80 >> bit)) == 0) {
        continue;
      }

      const struct keymap_entry* entry = &keymap[idx];
      if (entry->keycode == KEY_NONE || entry->keycode == KEY_FN) {
        continue;
      }

      if (entry->shift) {
        shift_needed = true;
      }

      // Modifier key (0xE0..0xE7)
      if (entry->keycode >= KEY_LCTRL && entry->keycode <= 0xe7) {
        modifiers |= (1 << (entry->keycode - KEY_LCTRL));
        continue;
      }

      // Normal key
      uint8_t code = entry->keycode;
      if (fn_active) {
        if (code >= KEY_1 && code <= KEY_9) {
          code = KEY_F1 + (code - KEY_1);
        } else if (code == KEY_0) {
          code = KEY_F10;
        }
      }

      // Duplicate key prevention (e.g. 'a' and 'A' pressed simultaneously)
      bool duplicate = false;
      uint8_t check_len = (key_count < key_max) ? key_count : key_max;
      for (uint8_t k = 0; k < check_len; k++) {
        if (report[2 + k] == code) {
          duplicate = true;
          break;
        }
      }
      if (!duplicate) {
        if (key_count < key_max) {
          report[2 + key_count] = code;
        }
        key_count++;
      }
    }
  }

  if (shift_needed) {
    modifiers |= MOD_LSHIFT;
  }

  // Overflow: fill all key slots with ErrorRollOver
  if (key_count > key_max) {
    for (uint8_t i = 0; i < key_max; i++) {
      report[2 + i] = KEY_ERROR_ROLLOVER;
    }
  }

  report[0] = modifiers;
  report[1] = 0x00;
}
