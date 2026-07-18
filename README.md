# ps4-colors

Set the LED lightbar colour on a PlayStation 4 DualShock 4 controller from the
command line.

## Build

```sh
make
```

The only dependencies are a C11 compiler (gcc, clang) and POSIX headers — no
external libraries needed.

## Install

```sh
sudo make install
```

Installs to `/usr/local/bin/ps4-colors` by default. Override the prefix:

```sh
make install PREFIX=~/.local
```

## Usage

```
ps4-colors ff0000      # red
ps4-colors #00ff88     # cyan-green
ps4-colors 0x0000ff    # blue
ps4-colors ffffff      # white
```

The tool detects all connected DS4 controllers (USB and Bluetooth) and sets the
lightbar colour on each one. If multiple controllers are present, all are
updated.

### Exit codes

| Code | Meaning                |
|------|------------------------|
| 0    | Success (≥1 controller set) |
| 1    | Bad colour argument     |
| 2    | No controllers found    |
| 3    | Scan or write error     |

## Permissions

Writing to `/dev/hidrawN` requires read/write access. On most modern Linux
desktops with `systemd-logind` and `uaccess`, the device node is automatically
accessible when you are logged in at the seat.

On headless systems or systems without `uaccess`, create a udev rule:

```udev
SUBSYSTEM=="hidraw", ATTRS{idVendor}=="054c", ATTRS{idProduct}=="05c4|09cc|0ba0", MODE="0660", GROUP="plugdev"
```

Then add your user to the `plugdev` group:

```sh
sudo usermod -a -G plugdev $USER
```

Re-login or run `udevadm trigger` for the change to take effect.

## Protocol

This tool implements the DualShock 4 output report protocol directly — no
kernel drivers or libraries required. It writes the appropriate HID output
report to `/dev/hidrawN` with the LED RGB values and (for Bluetooth) a valid
CRC32 checksum. Protocol details are derived from the Linux kernel source
(`drivers/hid/hid-playstation.c`).
