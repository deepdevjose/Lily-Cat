#include "AnimationEngine.h"
namespace pet {
namespace {
int8_t approach(int8_t current, int8_t target) { return current < target ? current+1 : current > target ? current-1 : current; }
constexpr int8_t sway[] = {0,1,2,2,1,0,-1,-2,-2,-1,0,0};
}
CatPose AnimationEngine::pose(PetState s, uint32_t age, uint32_t now) {
    if (!started_) { lastNow_ = blinkStart_ = now; started_ = true; }
    if (!blinking_ && elapsed(now, blinkStart_) >= blinkAt_) { blinking_ = true; blinkStart_ = now; }
    if (blinking_ && elapsed(now, blinkStart_) > 150) {
        blinking_ = false; blinkStart_ = now;
        random_ ^= random_ << 13; random_ ^= random_ >> 17; random_ ^= random_ << 5;
        blinkAt_ = 2500 + random_ % 4500;
    }
    CatPose p{}; p.state = s;
    const int8_t breathe = (now % 3200) >= 1600 ? 1 : 0;
    int8_t targetBody = breathe, targetHead = breathe;
    if (s == PetState::HAPPY || s == PetState::PLAYING || s == PetState::DANCE || s == PetState::POUNCE) {
        constexpr int8_t bounce[] = {0,-1,-3,-4,-3,-1,0,0};
        targetBody = bounce[(age/85)%8]; targetHead = targetBody;
    }
    if(s==PetState::STRETCH){targetBody=3;targetHead=-3;}
    if(s==PetState::POUNCE){targetBody=age<400?-8:1;targetHead=targetBody;}
    if (s == PetState::SLEEPING) { targetBody = 4+breathe; targetHead = 7+breathe; }
    // Quantized one-pixel easing when entering/leaving poses. No subpixel filtering.
    if (elapsed(now, lastNow_) >= 32) {
        bodyY_ = approach(bodyY_, targetBody); headY_ = approach(headY_, targetHead); lastNow_ = now;
    }
    p.bodyY = bodyY_; p.headY = headY_;
    p.tail = sway[(now/(s == PetState::PLAYING ? 65 : 170))%12];
    p.gaze = int8_t((now/2700)%3)-1;
    p.ear = (now%7300 < 240) ? 2 : 0;
    p.headTilt = s == PetState::CURIOUS ? 2 : 0;
    p.eyes = (s == PetState::SLEEPING || s == PetState::BLINK || blinking_) ? 0 : 3;
    if (s == PetState::HAPPY && age%1000 > 650) p.eyes = 1;
    if (s == PetState::SURPRISED) { p.eyes = 4; p.ear = -1; }
    if (s == PetState::ANGRY) p.eyes = 2;
    p.tongue = (s == PetState::CURIOUS && age > 900) || (s == PetState::HAPPY && age%800 > 400);
    p.particle = uint8_t((age/180)%8);
    if(s==PetState::DANCE){p.lean=sway[(age/100)%12];p.headTilt=p.lean;p.paw=(age/220)%2?-1:1;p.eyes=1;}
    if(s==PetState::STRETCH){p.paw=(age/600)%2?-1:1;p.eyes=1;p.tail=2;}
    if(s==PetState::YAWN){p.mouth=age>350&&age<1600?uint8_t(1+(age<900?age/300:(2000-age)/400)):1;p.eyes=0;p.headTilt=1;}
    if(s==PetState::GROOM){p.paw=-1;p.tongue=(age/160)%2;p.eyes=1;p.headTilt=-2;}
    if(s==PetState::LOVE){p.eyes=1;p.wink=(age/350)%3==1;p.paw=1;p.headTilt=1;}
    if(s==PetState::POUNCE){p.paw=(age/200)%2?-1:1;p.eyes=4;}
    if(s==PetState::CURIOUS)p.wink=age>1400;
    return p;
}
}
