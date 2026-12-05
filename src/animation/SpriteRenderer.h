#pragma once
#include "Canvas.h"
#include "AnimationEngine.h"
namespace pet {
class SpriteRenderer {
public:
    static void cat(Canvas& c, int x, int y, const CatPose& pose);
    static void paw(Canvas& c, int x, int y, Color color);
    static void heart(Canvas& c, int x, int y, Color color);
};
}
