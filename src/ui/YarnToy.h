#pragma once
#include "input/GestureRecognizer.h"
#include <array>
namespace pet {
// Touch capture belongs to the toy until release, including long drags over navigation.
class YarnToy {
public:
    void input(TouchSample sample, uint32_t now);
    void tick(uint32_t now);
    void cancel();
    Point position() const { return {int16_t(x_/256),int16_t(y_/256)}; }
    bool dragging() const { return captured_; }
    bool consumedStroke() const { return consumed_; }
    bool takeReward() { const bool r=reward_;reward_=false;return r; }
    const std::array<Point,8>& trail() const { return trail_; }
private:
    void award(uint32_t now);
    int32_t x_=110*256,y_=374*256,vx_=0,vy_=0;
    Point offset_{},lastFinger_{};
    bool down_=false,candidate_=false,captured_=false,consumed_=false,reward_=false,started_=false,awarded_=false;
    uint32_t candidateAt_=0,movedAt_=0,tickAt_=0,rewardAt_=0,trailAt_=0;
    std::array<Point,8> trail_{};
};
}
