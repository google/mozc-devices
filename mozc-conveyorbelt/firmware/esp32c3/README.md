# Firmware Development Guide

For the entire keyboard assembly, please refer to the
[Build Guide](../../buildguide.md), and for the PCB, refer to the
[Board Assembly Guide](../../board/README.md).

This directory contains the keyboard firmware for the **Seeed Studio XIAO
ESP32C3** developed for the Gboard Conveyor Belt version.

## Features

*   **Native BLE HID Keyboard (NimBLE)**: BLE HID Peripheral implementation
    using the ESP-IDF NimBLE stack. Supports Passkey authentication (fixed
    passkey: `600619`) and bonding persistence in NVS (automatic reconnection).
*   **Low-Power Tuning Experiments**: Configured via `sdkconfig.defaults` to
    evaluate coin-cell operation, including 80MHz CPU clock, 40MHz SPI flash,
    Automatic Light Sleep (Tickless Idle), disabled Brownout Detector, and
    minimum TX power (`-24 dBm`).
*   **USB Serial/JTAG Logging & Test Key**: Debug logs are available directly
    over USB Type-C (115200 bps), and pressing the on-board BOOT button (GPIO9)
    sends a test `'a'` keystroke.

## Directory Structure

*   `platformio.ini` : PlatformIO configuration file (ESP-IDF framework,
    `seeed_xiao_esp32c3`)
*   `CMakeLists.txt` : ESP-IDF project definition
*   `partitions.csv` : Flash partition table (`nvs`, `phy_init`, `factory`)
*   `sdkconfig.defaults` : ESP-IDF default configuration (NimBLE, power
    management, USB Serial/JTAG)
*   `src/` : Source code
    *   `main.c` : Main entry point (10ms polling task, boot-time bond clearing,
        BOOT button test)
    *   `ble_hid.h` / `ble_hid.c` : BLE HID Peripheral implementation using
        NimBLE
    *   `switches.h` / `switches.c` : 74HC166 shift register control (15
        cascaded ICs / 120 keys, bit-banging)
    *   `keymap.h` : Mapping table between the 120-key switch matrix and HID
        keycodes

## Development Environment Setup

Development uses [Visual Studio Code](https://code.visualstudio.com/) and the
**PlatformIO IDE** extension.

1.  Install **PlatformIO IDE** from the VS Code Extensions Marketplace.
2.  Open PlatformIO Home (house icon at the bottom of the screen, or Ant icon on
    the left sidebar > `PIO Home` > `Open`).
3.  Click **Projects** on the left menu > **Add Existing** on the top right, and
    select this directory (`esp32c3`).

## Building and Flashing

### 1. Building the Firmware

Click the **checkmark (PlatformIO: Build)** on the VS Code status bar at the
bottom, or run the following command in your terminal:

```bash
platformio run
```

### 2. Flashing the Board and Viewing Logs

1.  Connect the XIAO ESP32C3 to your PC via a USB cable.
2.  Click the **arrow mark (PlatformIO: Upload)** on the status bar at the
    bottom, or run:

```bash
platformio run -t upload
```

To inspect serial logs (115200 bps), click the **plug icon (PlatformIO: Serial
Monitor)** on the status bar or run:

```bash
platformio device monitor
```

--------------------------------------------------------------------------------

## Customizing Settings

### Bluetooth Configuration (`src/ble_hid.h`)

*   **Device Name**: Change the name displayed during pairing with
    `BLE_DEVICE_NAME` (default: `"Gboard Conveyorbelt"`).
*   **Passkey Code**: Change the 6-digit PIN code used during pairing with
    `BLE_PASSKEY` (default: `600619`).
*   **Transmit Power (TX Power)**: Adjust RF transmit power with
    `BLE_TX_POWER_LEVEL` (default: `ESP_PWR_LVL_N24` (-24 dBm)). Increase to
    `ESP_PWR_LVL_N12` or `ESP_PWR_LVL_N0` for longer range.
*   **Advertising Interval**: Adjust `BLE_ADV_INTERVAL_MIN_MS` /
    `BLE_ADV_INTERVAL_MAX_MS` (default: `100` ms).

### Keymap Customization (`src/keymap.h`)

*   Edit the `keymap[]` array to customize HID keycodes assigned to each
    physical switch and toggle Shift modifier flags (for uppercase letters and
    symbols).

### Hardware Pin Configuration (`src/switches.h`)

The connection pins between the board and XIAO ESP32C3 are assigned as follows:

*   **D0 (`GPIO2` / `PIN_74HC166_DATA`)**: Serial data output from 74HC166 (Q7)
*   **D1 (`GPIO3` / `PIN_74HC166_SCLK`)**: Shift clock
*   **D2 (`GPIO4` / `PIN_74HC166_SL`)**: Shift / Load switch

--------------------------------------------------------------------------------

## Troubleshooting

### Resetting Pairing Information (Clear Bonds)

When pairing with a new PC or smartphone, if the connection fails due to stale
bonding information, reset it with the following steps:

1.  Hold down the on-board **BOOT button (GPIO9)** while powering on or
    resetting the board.
2.  NVS will be erased on startup, clearing all stored BLE bonding information.
3.  Also remove ("Unpair" / "Forget") this keyboard from the Bluetooth settings
    screen on your host device (PC or smartphone) before re-pairing.

### Testing Without Switch Matrix Connected

While running normally, pressing the on-board **BOOT button (GPIO9)** injects a
test `'a'` keystroke (`0x04`), even without the switch PCB connected.
