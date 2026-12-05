#pragma once
#include "hardware/Board.h"
#include "display/DisplayController.h"
#include "input/TouchController.h"
#include "pet/PetEngine.h"
#include "storage/PetStorage.h"
namespace pet {
class PetApplication {
public:
    void begin();
    void tick();
private:
    Board board_{};DisplayController display_{};TouchController touch_{};
    PetEngine pet_{};PetStorage storage_{};GestureRecognizer gestures_{};
    Canvas canvas_{};AnimationEngine animation_{};UiRenderer renderer_{};PlayScreen play_{};
    UiModel model_{};TouchSample sample_{};
    Point strokeLast_{};
    bool stroking_=false,strokeHandled_=false;
    uint16_t strokeDistance_=0;uint32_t strokeAt_=0;
    bool ready_=false;uint32_t touchAt_=0,frameAt_=0,logAt_=0;
};
}
