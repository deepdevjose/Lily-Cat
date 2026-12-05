#include "Personality.h"
#include <algorithm>
namespace pet {
void Personality::begin(const PetData& data, uint32_t now) { data_ = data; tickAt_ = interactionAt_ = repeatAt_ = now; }
void Personality::tick(uint32_t now, PetState state) {
    const uint32_t seconds = elapsed(now, tickAt_) / 1000;
    if (!seconds) return;
    tickAt_ += seconds * 1000;
    const uint64_t oldMinute = data_.livedSeconds / 60;
    data_.livedSeconds += seconds;
    const uint64_t minutes = data_.livedSeconds / 60 - oldMinute;
    if (minutes) data_.happiness = uint8_t(std::max<int64_t>(0, int64_t(data_.happiness) - int64_t(minutes)));
    recoverySeconds_ += seconds;
    const uint32_t interval = state == PetState::SLEEPING ? 10 : 30;
    const uint32_t recovered = recoverySeconds_ / interval;
    recoverySeconds_ %= interval;
    data_.energy = uint8_t(std::min<uint32_t>(100, data_.energy + recovered));
}
void Personality::playReward(uint32_t now) {
    attend(now);data_.happiness=uint8_t(std::min(100,int(data_.happiness)+2));
    data_.affection=uint8_t(std::min(100,int(data_.affection)+1));
    if(data_.energy>0)--data_.energy;
}
PetState Personality::interact(GestureType type, uint32_t now) {
    if (elapsed(now, repeatAt_) > 2500) repeats_ = 0;
    repeats_ = std::min<uint8_t>(10, uint8_t(repeats_ + 1));
    repeatAt_ = interactionAt_ = now;
    data_.lastInteractionSeconds = data_.livedSeconds;
    const bool grumpy = data_.happiness < 20;
    const int gain = repeats_ > 2 ? 5 : 2;
    data_.happiness = uint8_t(std::min(100, int(data_.happiness) + gain));
    data_.affection = uint8_t(std::min(100, int(data_.affection) + 1));
    if (type == GestureType::SWIPE) {
        if (data_.energy < 5) return PetState::SLEEPING;
        data_.energy = uint8_t(data_.energy - 3); return PetState::PLAYING;
    }
    if (type == GestureType::DOUBLE_TAP) return PetState::SURPRISED;
    if (type == GestureType::LONG_PRESS) return PetState::CURIOUS;
    return grumpy ? PetState::ANGRY : PetState::HAPPY;
}
}
