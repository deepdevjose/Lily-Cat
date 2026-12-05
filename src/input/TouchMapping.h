#pragma once
#include "pet/PetState.h"
#ifndef PET_TOUCH_SWAP_XY
#define PET_TOUCH_SWAP_XY 0
#endif
#ifndef PET_TOUCH_MIRROR_X
#define PET_TOUCH_MIRROR_X 0
#endif
#ifndef PET_TOUCH_MIRROR_Y
#define PET_TOUCH_MIRROR_Y 0
#endif
namespace pet {
inline bool mapTouch(Point raw,Point& result) {
    // Rotation 0 portrait: native coordinates; other mounting directions are explicit build options.
    const int rawWidth=PET_TOUCH_SWAP_XY?480:222,rawHeight=PET_TOUCH_SWAP_XY?222:480;
    if(raw.x<0||raw.y<0||raw.x>=rawWidth||raw.y>=rawHeight)return false;
    result=PET_TOUCH_SWAP_XY?Point{raw.y,raw.x}:raw;
    if(PET_TOUCH_MIRROR_X)result.x=221-result.x;
    if(PET_TOUCH_MIRROR_Y)result.y=479-result.y;
    return true;
}
}
