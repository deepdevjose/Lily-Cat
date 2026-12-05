#pragma once
#include "PetState.h"
#include "input/GestureRecognizer.h"
namespace pet {
class Personality {
public:
    void begin(const PetData& data, uint32_t now);
    void tick(uint32_t now, PetState state);
    PetState interact(GestureType type, uint32_t now);
    void attend(uint32_t now) { interactionAt_=now;data_.lastInteractionSeconds=data_.livedSeconds; }
    void playReward(uint32_t now);
    bool sleepy(uint32_t now) const { return elapsed(now, interactionAt_) >= 90000 || data_.energy < 15; }
    const PetData& data() const { return data_; }
    PetData& settings() { return data_; }
private:
    PetData data_{};
    uint32_t tickAt_ = 0, interactionAt_ = 0, repeatAt_ = 0, recoverySeconds_ = 0;
    uint8_t repeats_ = 0;
};
}
