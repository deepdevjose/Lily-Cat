#pragma once
#include "Personality.h"
namespace pet {
class PetEngine {
public:
    void begin(const PetData& data, uint32_t now);
    void tick(uint32_t now);
    void interact(GestureType type, uint32_t now);
    void react(PetState state,uint32_t now,uint32_t duration=2400);
    void toyActivity(uint32_t now,bool reward);
    void previewPet(uint32_t now);
    PetState state() const { return state_; }
    uint32_t stateAge(uint32_t now) const { return elapsed(now, stateAt_); }
    Personality& personality() { return personality_; }
    const Personality& personality() const { return personality_; }
private:
    void enter(PetState state, uint32_t now, uint32_t duration);
    uint32_t random();
    Personality personality_{};
    PetState state_ = PetState::IDLE;
    uint32_t stateAt_ = 0, duration_ = 0, autonomousAt_ = 0, rng_ = 0x6713bcd9;
};
}
