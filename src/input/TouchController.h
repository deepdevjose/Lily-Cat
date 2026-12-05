#pragma once
#include <touch/TouchClassCST226.h>
#include "GestureRecognizer.h"
namespace pet {
class TouchController {
public:
    bool begin();
    TouchSample sample();
    Point raw() const { return raw_; }
    bool ready() const { return ready_; }
private:
    TouchClassCST226 driver_{}; // Manufacturer's concrete CST226SE driver, no runtime allocation.
    Point raw_{};
    bool ready_=false;
};
}
