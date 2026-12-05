#pragma once
#include <TFT_eSPI.h>
#include "animation/Canvas.h"
#include "DirtyRegion.h"
namespace pet {
class DisplayController {
public:
    bool begin();
    void present(const Canvas& canvas);
    void diagnosticPattern();
private:
    TFT_eSPI tft_{};
    std::array<uint8_t,kWidth*kHeight> previous_{};
    std::array<uint16_t,kWidth*2*kBandRows*2> transfer_{};
    bool first_=true;
};
}
