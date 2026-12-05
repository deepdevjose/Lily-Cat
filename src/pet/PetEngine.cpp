#include "PetEngine.h"
namespace pet {
uint32_t PetEngine::random() { rng_ ^= rng_ << 13; rng_ ^= rng_ >> 17; rng_ ^= rng_ << 5; return rng_; }
void PetEngine::begin(const PetData& data, uint32_t now) {
    personality_.begin(data, now); rng_ ^= now + uint32_t(data.livedSeconds);
    enter(PetState::IDLE, now, 0); autonomousAt_ = now;
}
void PetEngine::enter(PetState s, uint32_t now, uint32_t duration) { state_ = s; stateAt_ = now; duration_ = duration; }
void PetEngine::tick(uint32_t now) {
    personality_.tick(now, state_);
    if (duration_ && elapsed(now, stateAt_) >= duration_) enter(PetState::IDLE, now, 0);
    if (state_ != PetState::IDLE) return;
    if (personality_.sleepy(now)) { enter(PetState::SLEEPING, now, 0); return; }
    if (elapsed(now, autonomousAt_) < 5500) return;
    autonomousAt_ = now;
    if (!personality_.data().autonomous) return;
    switch (random() % 9) {
    case 0: enter(PetState::CURIOUS, now, 2200); break;
    case 1: enter(personality_.data().happiness < 25 ? PetState::ANGRY : PetState::HAPPY, now, 2000); break;
    case 2: enter(PetState::STRETCH,now,2600);break;
    case 3: enter(PetState::GROOM,now,2800);break;
    case 4: enter(PetState::YAWN,now,2200);break;
    case 5: enter(PetState::DANCE,now,2600);break;
    default: enter(PetState::BLINK, now, 180); break;
    }
}
void PetEngine::interact(GestureType type, uint32_t now) {
    const PetState s = personality_.interact(type, now);
    enter(s, now, s == PetState::PLAYING ? 4200 : s == PetState::SLEEPING ? 6000 : 2200);
    autonomousAt_ = now;
}
void PetEngine::react(PetState s,uint32_t now,uint32_t duration) { enter(s,now,duration);autonomousAt_=now;personality_.attend(now); }
void PetEngine::toyActivity(uint32_t now,bool reward) {
    personality_.attend(now);
    if(reward){personality_.playReward(now);enter(PetState::POUNCE,now,900);autonomousAt_=now;}
}
void PetEngine::previewPet(uint32_t now) { if (state_ == PetState::IDLE || state_ == PetState::SLEEPING) enter(PetState::HAPPY, now, 700); }
}
