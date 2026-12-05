# Hardware sources and mapping

Primary source: [T-Pico2](https://github.com/Xinyuan-LilyGO/Lilygo-T-Pico2/tree/6096d0b3829e49168ddd0b9fea6e4f233f1b9718).
Inspected platformio.ini, CapacitiveTouch.ino/utilities.h, Factory.ino and
TFT_eSPI Setup214, ST7796_Init/Rotation and RP2040 processor implementation.
T-Pico2 omits SensorLib despite using its headers. SensorLib 0.1.6 is taken from
[official PicoPro](https://github.com/Xinyuan-LilyGO/LilyGo-T-PicoPro/tree/740bf4878e74e289641c46bb0fd6c1d256c5805d/lib/SensorLib).
PicoPro's `0xcb_helios` RP2040 environment must not replace the RP2350 target.

| Function | RP2350 GPIO / XL9535 bit |
|---|---|
| Shared I2C SDA / SCL | GPIO 0 / 1 |
| SPI MISO / MOSI / clock | GPIO 4 / 7 / 6 |
| LCD CS / DC | GPIO 8 / 9 |
| SD CS (kept inactive) | GPIO 5 |
| XL9535 address | 0x24 |
| LCD reset / backlight | expander 0 / 1 |
| Touch reset / interrupt | expander 2 / 4 |
| C6 enable | expander 3 |

Boot: configure SPI pins and deselect both devices; start shared Wire; wait
50 ms; initialize expander, set output latch and PORT0 direction; wait 50 ms;
pulse LCD reset low 100 ms, touch reset low 100 ms; backlight low for 500 ms;
initialize ST7796 at rotation 0, BGR, inversion ON and the official CGRAM offsets;
draw gato; enable backlight; initialize CST226SE through its official driver.
Wire reads have a 3 ms stream timeout. All long delays are boot-only.

PORT0 mask 0xf0 keeps touch IRQ and unused bits as inputs. The manufacturer
example's 0x00 would drive the IRQ. Expander indices are never passed as MCU
GPIO numbers. Touch is polled, without MCU interrupt wiring. C6 enable remains
low. No PMU charger parameters are changed.

Rotation 0 uses native portrait coordinates without swaps/mirrors. Physical
alignment must be checked with Settings diagnostics. Compile-time options
PET_TOUCH_SWAP_XY, PET_TOUCH_MIRROR_X and PET_TOUCH_MIRROR_Y allow confirmed
mounting differences. Bounds are checked before gestures; invalid and
multitouch samples cancel strokes. No controller registers were invented.

Vendored CST226 changes: expose last-read success; initialize command buffers;
fail initialization on failed command reads; copy only reported touch points.
The manufacturer protocol and ST7796 init sequence remain in the drivers.
