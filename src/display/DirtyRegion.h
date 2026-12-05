#pragma once
#include "animation/Canvas.h"
namespace pet {
constexpr int kBandRows=4;
struct DirtyRegion { int x=0,y=0,w=0,h=0; };
inline DirtyRegion dirtyBand(const Canvas& canvas,const uint8_t* previous,int y,bool force) {
    int left=kWidth,right=-1;
    for(int row=y;row<y+kBandRows && row<kHeight;++row)
        for(int x=0;x<kWidth;++x)if(force||canvas.at(x,row)!=previous[row*kWidth+x]) {
            if(x<left)left=x;
            if(x>right)right=x;
        }
    return {left,y,right-left+1,kBandRows};
}
}
