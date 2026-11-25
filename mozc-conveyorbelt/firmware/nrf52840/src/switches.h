// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.

#ifndef _SWITCHES_H_
#define _SWITCHES_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// =============================================================================
// 74HC166 Key Matrix Hardware Configuration
// =============================================================================
// Cascaded 74HC166 shift registers count (15 ICs * 8 bits = 120 key switches)
#define SHIFT_REGISTERS_COUNT 15
#define SHIFT_BITS            (SHIFT_REGISTERS_COUNT * 8)
#define SHIFT_BYTES           (SHIFT_BITS / 8)

// Pin mapping (Seeed Studio XIAO nRF52840)
// D4 (Pin 5) -> Data In (Q7 serial output from 74HC166)
// D5 (Pin 6) -> SCLK (Serial Clock)
// D6 (Pin 7) -> S/L (Shift / Synchronous Load)
#define PIN_74HC166_DATA      D4
#define PIN_74HC166_SCLK      D5
#define PIN_74HC166_SL        D6

// Function (Fn) key switch position (Byte 13, Bit 0 -> Switch #104)
#define FN_KEY_BYTE_INDEX     13
#define FN_KEY_BIT_MASK       0x01

void switches_init(void);
void switches_poll(uint8_t* report, uint8_t size);

#ifdef __cplusplus
}
#endif

#endif  // _SWITCHES_H_

