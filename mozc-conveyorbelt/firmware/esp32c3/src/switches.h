// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.

#ifndef _SWITCHES_H_
#define _SWITCHES_H_

#include <stdint.h>
#include "driver/gpio.h"

// =============================================================================
// 74HC166 Key Matrix Hardware Configuration
// =============================================================================
// Cascaded 74HC166 shift registers count (15 ICs * 8 bits = 120 key switches)
#define SHIFT_REGISTERS_COUNT 15
#define SHIFT_BITS            (SHIFT_REGISTERS_COUNT * 8)
#define SHIFT_BYTES           (SHIFT_BITS / 8)

// Pin mapping (Default: Seeed Studio XIAO ESP32C3)
// D0: GPIO2 -> Data In (Q7 serial output from 74HC166)
// D1: GPIO3 -> SCLK (Serial Clock)
// D2: GPIO4 -> S/L (Shift / Synchronous Load)
#define PIN_74HC166_DATA      GPIO_NUM_2
#define PIN_74HC166_SCLK      GPIO_NUM_3
#define PIN_74HC166_SL        GPIO_NUM_4

// Function (Fn) key switch position (Byte 13, Bit 0 -> Switch #104)
#define FN_KEY_BYTE_INDEX     13
#define FN_KEY_BIT_MASK       0x01

void switches_init(void);
void switches_poll(uint8_t* report, uint8_t size);

#endif  // _SWITCHES_H_
