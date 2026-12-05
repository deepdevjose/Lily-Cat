#pragma once
#include "pet/PetState.h"

namespace pet {
enum class GestureType : uint8_t { NONE, DOWN, TAP, DOUBLE_TAP, LONG_PRESS, SWIPE };
struct Gesture { GestureType type = GestureType::NONE; Point start{}; Point end{}; };
struct TouchSample { bool down = false; Point point{}; bool valid = true; };
class GestureRecognizer {
public:
    Gesture update(TouchSample sample, uint32_t now);
    void cancel();
private:
    bool candidate_ = false, pressed_ = false, longSent_ = false, moved_ = false, previousTap_ = false;
    uint32_t candidateSince_ = 0, downAt_ = 0, tapAt_ = 0;
    Point start_{}, last_{}, tapPoint_{};
};
}
