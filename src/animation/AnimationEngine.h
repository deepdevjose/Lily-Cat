#pragma once
#include "pet/PetState.h"
namespace pet {
struct CatPose {
    int8_t bodyY = 0, headY = 0, headTilt = 0, tail = 0, gaze = 0, ear = 0;
    uint8_t eyes = 3, particle = 0, mouth = 0;
    int8_t paw = 0, gazeY = 0, lean = 0;
    bool wink = false;
    bool tongue = false;
    PetState state = PetState::IDLE;
};
class AnimationEngine {
public:
    CatPose pose(PetState state, uint32_t age, uint32_t now);
private:
    uint32_t blinkAt_ = 3200, blinkStart_ = 0, random_ = 0x98231ab5, lastNow_ = 0;
    bool blinking_ = false, started_ = false;
    int8_t bodyY_ = 0, headY_ = 0;
};
}
