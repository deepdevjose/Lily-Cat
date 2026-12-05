#pragma once
#include <cstdint>

namespace pet {
enum class PetState : uint8_t { IDLE, BLINK, HAPPY, CURIOUS, PLAYING, SLEEPING, SURPRISED, ANGRY, STRETCH, YAWN, GROOM, DANCE, POUNCE, LOVE, COUNT };
constexpr const char* stateName(PetState s) {
    switch (s) {
    case PetState::IDLE: return "CONTENT";
    case PetState::BLINK: return "BLINK";
    case PetState::HAPPY: return "PURRING";
    case PetState::CURIOUS: return "CURIOUS";
    case PetState::PLAYING: return "PLAYFUL";
    case PetState::SLEEPING: return "DREAMING";
    case PetState::SURPRISED: return "OH!";
    case PetState::ANGRY: return "GRUMPY";
    case PetState::STRETCH: return "STRETCHING";
    case PetState::YAWN: return "YAAAWN";
    case PetState::GROOM: return "BATH TIME";
    case PetState::DANCE: return "HAPPY DANCE";
    case PetState::POUNCE: return "GOT IT!";
    case PetState::LOVE: return "LOVE YOU";
    case PetState::COUNT: break;
    }
    return "";
}
struct PetData {
    uint8_t happiness = 75;
    uint8_t energy = 80;
    uint8_t affection = 25;
    uint8_t brightness = 12; // Manufacturer backlight: 1..16.
    bool autonomous = true;
    uint64_t livedSeconds = 0;
    uint64_t lastInteractionSeconds = 0; // Pet lifetime, not an invented wall clock.
};
struct Point { int16_t x = 0; int16_t y = 0; };
constexpr bool headContains(Point p) { return p.x >= 40 && p.x < 176 && p.y >= 184 && p.y < 306; }
constexpr uint32_t elapsed(uint32_t now, uint32_t then) { return now - then; }
}
