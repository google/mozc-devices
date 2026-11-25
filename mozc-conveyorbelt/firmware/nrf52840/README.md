# Firmware Development Guide

For the entire keyboard assembly, please refer to the [Build Guide](../../buildguide.md), and for the PCB, refer to the [Board Assembly Guide](../../board/README.md).

This directory contains the keyboard firmware for the **Seeed Studio XIAO nRF52840 (XIAO BLE)** developed for the Gboard Conveyor Belt version.

## Features
* **Stable Operation on Coin Cell Battery**: Nordic nRF52840's ultra-low power architecture enables stable operation even on small coin cell batteries such as CR1220.
* **Native BLE HID Keyboard**: Supports PIN-free Just Works pairing (LESC + Bonding) and automatic reconnection.
* **LED Status Indicators**: The on-board RGB LED indicates boot, advertising, connected, key press, error, and bond-clearing states.
* **Easy Flashing via UF2**: No dedicated programmer required. Direct flashing via USB drag-and-drop ([`../prebuilt/nrf52840.uf2`](../prebuilt/nrf52840.uf2)) or PlatformIO is supported.

## Directory Structure
* `platformio.ini` : PlatformIO configuration file (Adafruit nRF52 core environment)
* `src/` : Source code
  * `main.cpp` : Main loop (10ms polling, key transmission, boot-time bond clearing, D0 test input)
  * `ble_hid.h` / `ble_hid.cpp` : BLE HID Peripheral implementation using Adafruit Bluefruit
  * `switches.h` / `switches.cpp` : 74HC166 shift register control (bit-banging)
  * `keymap.h` : Mapping table between the 120-key switch matrix and HID keycodes
  * `led.h` / `led.cpp` : On-board RGB LED status indicator control
  * `log.h` : Serial debug logging macros

## Development Environment Setup

Development uses [Visual Studio Code](https://code.visualstudio.com/) and the **PlatformIO IDE** extension.

1. Install **PlatformIO IDE** from the VS Code Extensions Marketplace.
2. Open PlatformIO Home (house icon at the bottom of the screen, or Ant icon on the left sidebar > `PIO Home` > `Open`).
3. Click **Projects** on the left menu > **Add Existing** on the top right, and select this directory (`nrf52840`).

## Building and Flashing

### 1. Building the Firmware
Click the **checkmark (PlatformIO: Build)** on the VS Code status bar at the bottom, or run the following command in your terminal:

```bash
platformio run
```

When the build is complete, `firmware.hex` and `firmware.zip` will be generated under `.pio/build/seeed_xiao_nrf52840/`.

### 2. Flashing the Board

#### Method A: Direct Flashing from PlatformIO
1. Connect the XIAO nRF52840 to your PC via a USB cable.
2. Click the **arrow mark (PlatformIO: Upload)** on the status bar at the bottom.

#### Method B: Flashing a UF2 File by Mounting as a USB Drive
1. With the board connected via USB, **press the small reset button twice quickly (double-tap)** on the side.
2. A mass storage device (USB drive) named **`XIAO-BOOT`** will be mounted on your PC.
3. Drag and drop the pre-built [`../prebuilt/nrf52840.uf2`](../prebuilt/nrf52840.uf2) (or a UF2 file converted from the built `firmware.hex`) onto the drive. Flashing will complete and the board will automatically reboot.

---

## LED Status Indicators
The on-board RGB LED indicates the current operating state:
* **Solid Red**: Right after power-on (~0.5s) or on pairing/disconnection error (~0.3s)
* **Blinking Blue**: BLE advertising (waiting for connection)
* **Solid Green**: BLE connected (secured link established)
* **Yellow Flash**: Key press detected while connected (60ms)
* **Fast Blinking Red**: Clearing stored bonds on startup

---

## Customizing Settings

### Bluetooth Configuration (`src/ble_hid.h`)
* **Device Name**: Change the name displayed during pairing with `BLE_DEVICE_NAME` (default: `"Gboard Conveyorbelt"`).
* **Manufacturer / Model Name**: Customize `BLE_MANUFACTURER_NAME` (default: `"Gboard DIY team"`) and `BLE_MODEL_NUMBER` (default: `"Conveyorbelt-nRF52840-1"`).
* **Transmit Power (TX Power)**: Adjust RF transmit power with `BLE_TX_POWER_DBM`. Typically, `0` (0 dBm) achieves both sufficient range (1–2m) and low power consumption (~4.8mA peak).

### Keymap Customization (`src/keymap.h`)
* Edit the `keymap[]` array to customize HID keycodes assigned to each physical switch and toggle Shift modifier flags (for uppercase letters and symbols).

### Hardware Pin Configuration (`src/switches.h`)
The connection pins between the board and XIAO are assigned as follows:
* **D4 (`PIN_74HC166_DATA`)**: Serial data output from 74HC166 (Q7) (Pin 5)
* **D5 (`PIN_74HC166_SCLK`)**: Shift clock (Pin 6)
* **D6 (`PIN_74HC166_SL`)**: Shift / Load switch (Pin 7)

---

## Troubleshooting

### Resetting Pairing Information (Clear Bonds)
When pairing with a new PC or smartphone, if the connection fails due to stale bonding information, reset it with the following steps:

1. Connect the **D0 pin** (`TEST_BUTTON_PIN`) to GND and power on the board.
2. Immediately on startup, the red LED will blink rapidly for ~1.5 seconds and all stored bonding information in internal Flash (InternalFS) will be cleared.
3. Also remove ("Unpair" / "Forget") this keyboard from the Bluetooth settings screen on your host device (PC or smartphone) before re-pairing.

### Testing Without Switch Matrix Connected
While running normally, connecting the **D0 pin** to GND injects a test `'a'` keystroke (`0x04`), even without the switch PCB connected.
