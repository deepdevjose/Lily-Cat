#include "TouchController.h"
#include "TouchMapping.h"
#include <REG/CSTxxxConstants.h>
#include "hardware/Board.h"
#include <Wire.h>
namespace pet {
bool TouchController::begin() {
    // Resets already handled by XL9535. Passing 2/4 here would operate RP GPIO2/4.
    driver_.setPins(-1,-1);
    ready_=driver_.begin(Wire,CST226SE_SLAVE_ADDRESS,pins::Sda,pins::Scl);
    driver_.setSwapXY(false);driver_.setMirrorXY(false,false);Wire.setTimeout(3);
    return ready_;
}
TouchSample TouchController::sample() {
    if(!ready_)return {false,{},false};
    int16_t x[5]{},y[5]{};
    const uint8_t count=driver_.getPoint(x,y,5);
    if(!driver_.lastReadOk() || count>1)return {false,{},false};
    if(!count)return {};
    raw_={x[0],y[0]};Point mapped{};
    if(!mapTouch(raw_,mapped))return {false,{},false};
    return {true,mapped,true};
}
}
