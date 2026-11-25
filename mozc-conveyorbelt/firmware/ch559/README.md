# Firmware Development Guide

For the entire keyboard assembly, please refer to the
[Build Guide](../../buildguide.md).

## File List

-   `keymap.h` : Keymap definitions
-   `main.c` : Source file for the main chip
-   `makefile` : Build configuration
-   `switches.h` / `switches.c` : Source files for key switch and shift register
    control
-   `chlib/` : Common library (automatically fetched during build)

## Guide to Developing Your Own Firmware

### Build Environment Setup

Firmware is compiled with [SDCC](https://sdcc.sourceforge.net/) and flashed with
[ch559flasher](https://github.com/toyoshim/ch559flasher).

-   **Debian / Ubuntu**:

    ```sh
    sudo apt install sdcc binutils
    ```
-   **Windows**:

    ```powershell
    winget install sdcc
    ```

Installing `ch559flasher` (requires Rust / Cargo):

```sh
cargo install --git https://github.com/toyoshim/ch559flasher.git
```

### Build and Flash

Running `make` automatically clones the required library (`chlib`) and builds
the firmware (`mozc.bin`).

```sh
# Build
make

# Flash (execute while USB is connected with SW4 held down)
make program

# Flash and run
make run
```

If flashing with `ch559flasher` does not work (e.g. device is not recognized,
USB driver setup is required) or installing the tool is difficult, press and
hold `SW4` (BOOT switch) while connecting the USB cable to enter bootloader mode
and flash the built `mozc.bin` using the official WCH development tool
([WCHISPTool](http://www.wch.cn/downloads/WCHISPTool_Setup_exe.html)).

### Standard Output

Debug output is emitted from UART0 (TXD: P0.3) of the CH559L at 115200bps. You
can inspect logs by connecting a serial converter to the `TXD` land on the
board.

### Customizing the Keymap

To modify the key layout, edit the `keymap` array in `keymap.h`. Each key entry
is assigned a HID Usage ID and a Shift flag.
