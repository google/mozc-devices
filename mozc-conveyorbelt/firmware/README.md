# Firmware Development Guide

For the entire keyboard assembly, please refer to the
[Build Guide](../buildguide.md), and for the PCB, refer to the
[Board Assembly Guide](../board/README.md).

This directory contains the firmware for multiple microcontrollers used and
evaluated during the development of the Gboard Conveyor Belt version.
Development initially started with the WCH CH559, which was abandoned due to PCB
and mounting size constraints, followed by an evaluation on the Seeed Studio
XIAO ESP32C3, which was not adopted due to power consumption constraints.
Ultimately, the firmware for the **Seeed Studio XIAO nRF52840 (XIAO BLE)** was
adopted for its compact form factor and ultra-low power consumption suitable for
coin cell battery operation.

## Pre-built Firmware (`prebuilt/`)

Pre-built firmware for the adopted XIAO nRF52840 version is located under
[`prebuilt/`](./prebuilt/). If you do not need to customize the keymap or
Bluetooth settings, you can flash it directly without setting up a build
environment.

-   [`prebuilt/nrf52840.uf2`](./prebuilt/nrf52840.uf2) : UF2 image that can be
    flashed by dragging and dropping onto the `XIAO-BOOT` drive mounted in
    bootloader mode (double-tap the reset button on the side of the board)
-   [`prebuilt/nrf52840.hex`](./prebuilt/nrf52840.hex) : Firmware binary in
    Intel HEX format

For detailed flashing and pairing instructions, please refer to
[`nrf52840/README.md`](./nrf52840/README.md).

## Firmware List

For details on the development environment, build steps, and customization for
each target, please refer to the `README.md` file in each directory.

-   [**`nrf52840/`** (Adopted)](./nrf52840/README.md)
    -   BLE HID keyboard firmware for the **Seeed Studio XIAO nRF52840 (XIAO
        BLE)** (PlatformIO / Adafruit Bluefruit). This is the final adopted
        version, achieving stable operation on small coin cell batteries (such
        as CR1220) thanks to its ultra-low power architecture. See
        [`nrf52840/README.md`](./nrf52840/README.md) for details.
-   [**`esp32c3/`** (Prototype / Not Adopted)](./esp32c3/README.md)
    -   BLE HID keyboard firmware for the **Seeed Studio XIAO ESP32C3**
        (PlatformIO / ESP-IDF). Not adopted due to power consumption
        constraints. See [`esp32c3/README.md`](./esp32c3/README.md) for details.
-   [**`ch559/`** (Prototype / Not Adopted)](./ch559/README.md)
    -   Early prototype BLE HID keyboard firmware combining the **WCH CH559**
        USB host stack with a USB Bluetooth dongle (SDCC). Not adopted due to
        size constraints. See [`ch559/README.md`](./ch559/README.md) for
        details.
