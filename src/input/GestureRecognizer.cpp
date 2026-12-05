#include "GestureRecognizer.h"
#include <cstdlib>

namespace pet {
namespace {
int distance(Point a, Point b) { return std::abs(int(a.x)-b.x) + std::abs(int(a.y)-b.y); }
}
void GestureRecognizer::cancel() { *this = GestureRecognizer{}; }
Gesture GestureRecognizer::update(TouchSample s, uint32_t now) {
    // Invalid/multitouch reports cancel a stroke; never turn an I2C error into a tap.
    if (!s.valid) { cancel(); return {}; }
    if (s.down && (s.point.x < 0 || s.point.x >= 222 || s.point.y < 0 || s.point.y >= 480)) {
        cancel(); return {};
    }
    if (s.down != candidate_) { candidate_ = s.down; candidateSince_ = now; }
    if (s.down && pressed_) {
        last_ = s.point;
        if (distance(start_, last_) > 18) moved_ = true;
    }
    if (candidate_ != pressed_ && elapsed(now, candidateSince_) >= 20) {
        pressed_ = candidate_;
        if (pressed_) {
            start_ = last_ = s.point; downAt_ = now; longSent_ = moved_ = false;
            return {GestureType::DOWN, start_, last_};
        }
        if (longSent_) return {};
        if (distance(start_, last_) >= 42 && elapsed(now, downAt_) < 1200) {
            previousTap_ = false; return {GestureType::SWIPE, start_, last_};
        }
        if (moved_ || elapsed(now, downAt_) > 650) return {};
        const bool twice = previousTap_ && elapsed(now, tapAt_) <= 330 && distance(tapPoint_, start_) <= 30;
        previousTap_ = !twice; tapAt_ = now; tapPoint_ = start_;
        return {twice ? GestureType::DOUBLE_TAP : GestureType::TAP, start_, last_};
    }
    if (pressed_ && candidate_ && !longSent_ && !moved_ && elapsed(now, downAt_) >= 650) {
        longSent_ = true; previousTap_ = false;
        return {GestureType::LONG_PRESS, start_, last_};
    }
    return {};
}
}
