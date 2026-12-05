# Troubleshooting

- Espressif USB device: rotate the USB-C connector at the board. It selects a
  different processor, not a different firmware environment.
- Upload fails: use RP2350 BOOT + RESET, check `lsusb`, USB cable data support,
  device permissions and actual port. On Fedora add the user to dialout if
  serial access is denied; log out/in. BOOT volume copy uses desktop permissions.
- Black LCD: inspect serial for XL9535 error; check backlight and reset using
  official pin mapping. A successful SPI configuration cannot detect a missing
  panel. Do not reinterpret expander bits as GPIOs.
- Swapped red/blue: Setup214 specifies BGR and inversion; check those flags and
  test the native DisplayController diagnostic pattern on the physical LCD.
- Touch rotated or mirrored: use raw/mapped diagnostics and the four corners.
  Change only the confirmed mapping build flags, then rebuild. Do not guess
  controller registers. Failed initialization keeps the animated pet running
  and reports `TOUCH UNAVAILABLE`.
- Storage unformatted: hold the storage row in Settings to initialize only the
  reserved 1 MiB partition. Corruption or write errors need diagnosis rather
  than automatic erasure. Firmware code updates preserve FS when the partition
  layout remains identical; changing layout or full-chip erase does not.
- Slow frames: inspect frame_us/missed counters. Use fewer scene changes or
  lower render frequency before raising SPI above the official 40 MHz.
