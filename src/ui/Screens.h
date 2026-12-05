#pragma once
#include "animation/Canvas.h"
#include "animation/AnimationEngine.h"
#include "input/GestureRecognizer.h"
#include "YarnToy.h"

namespace pet {
enum class Screen : uint8_t { Pet, Status, Play, Settings };
enum class StorageHealth : uint8_t { Ready, Unformatted, IoError, Recovered, Corrupt };
struct UiModel {
    Screen screen = Screen::Pet;
    PetData data{};
    PetState state = PetState::IDLE;
    StorageHealth storage = StorageHealth::Unformatted;
    uint32_t uptimeSeconds = 0;
    uint32_t frameMicros = 0;
    uint32_t missedFrames = 0;
    Point raw{}, mapped{};
    bool touchReady = false, diagnostics = false, touchDown = false;
    uint16_t score = 0;
    uint32_t affectionAt = 0;
    Point affectionPoint{};
    bool showAffection = false;
};
void drawChrome(Canvas& canvas, const UiModel& model);
void drawMeter(Canvas& canvas, int y, const char* label, uint8_t value, Color color);
void drawHome(Canvas& canvas, const UiModel& model, const CatPose& pose, uint32_t now);
void drawStatus(Canvas& canvas, const UiModel& model);
void drawSettings(Canvas& canvas, const UiModel& model);
class PlayScreen {
public:
    Point target(uint32_t) const { return toy_.position(); }
    void input(TouchSample sample,uint32_t now) { toy_.input(sample,now); }
    void tick(uint32_t now) { toy_.tick(now); }
    void cancel() { toy_.cancel(); }
    bool dragging() const { return toy_.dragging(); }
    bool consumedStroke() const { return toy_.consumedStroke(); }
    bool takeReward(uint32_t now);
    uint16_t score() const { return score_; }
    void draw(Canvas& canvas,const UiModel& model,const CatPose& pose,uint32_t now) const;
private:
    YarnToy toy_{};
    uint16_t score_=0,combo_=0;
    uint32_t hitAt_=0;
    bool hasHit_=false;
};
class UiRenderer {
public:
    void render(Canvas& canvas, const UiModel& model, const CatPose& pose, const PlayScreen& play, uint32_t now);
private:
    Screen last_ = Screen::Pet;
    uint32_t transitionAt_ = 0;
};
}
