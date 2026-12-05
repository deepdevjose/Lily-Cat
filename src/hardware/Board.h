#pragma once
#include <ExtensionIOXL9555.hpp>
#include <cstdint>
namespace pet {
// RP2350 GPIOs and XL9535 bits are different address spaces.
namespace pins {
constexpr uint8_t Sda=0,Scl=1,Miso=4,Mosi=7,Sck=6,LcdCs=8,LcdDc=9,SdCs=5;
constexpr uint8_t ExpanderAddress=0x24,LcdReset=0,Backlight=1,TouchReset=2,WifiEnable=3,TouchIrq=4;
}
class Board {
public:
    bool begin();
    bool brightness(uint8_t value);
private:
    ExtensionIOXL9555 io_{};
    uint8_t level_=0;
};
}
