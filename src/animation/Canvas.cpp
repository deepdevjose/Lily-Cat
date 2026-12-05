#include "Canvas.h"
#include <algorithm>
#include <cstring>
#include <cstdlib>
namespace pet {
namespace {
// Original compact 3x5 UI typeface, deliberately pixel aligned.
struct Glyph { char c; uint16_t bits; };
constexpr Glyph font[] = {
    {'A',0x7b6d},{'B',0x6bae},{'C',0x7927},{'D',0x6b6e},{'E',0x79a7},{'F',0x79a4},
    {'G',0x796f},{'H',0x5bed},{'I',0x7497},{'J',0x126a},{'K',0x5bad},{'L',0x4927},
    {'M',0x5fed},{'N',0x5ffd},{'O',0x7b6f},{'P',0x7be4},{'Q',0x7b7b},{'R',0x7bed},
    {'S',0x79cf},{'T',0x7492},{'U',0x5b6f},{'V',0x5b6a},{'W',0x5bfd},{'X',0x5aad},
    {'Y',0x5a92},{'Z',0x72a7},{'0',0x7b6f},{'1',0x2c97},{'2',0x73e7},{'3',0x73cf},
    {'4',0x5bc9},{'5',0x79cf},{'6',0x79ef},{'7',0x7292},{'8',0x7bef},{'9',0x7bcf},
    {':',0x0410},{'.',0x0002},{'-',0x01c0},{'/',0x12a4},{'!',0x2492},{'?',0x7282},
    {'+',0x05d0},{'%',0x52a5},{'<',0x1544},{'>',0x4454}
};
uint16_t glyph(char c) {
    if (c >= 'a' && c <= 'z') c = char(c-'a'+'A');
    for (const auto& g : font) if (g.c == c) return g.bits;
    return 0;
}
}
void Canvas::clear(Color c) { pixels_.fill(c); }
void Canvas::pixel(int x, int y, Color c) { if (x>=0 && x<kWidth && y>=0 && y<kHeight) pixels_[y*kWidth+x]=c; }
void Canvas::rect(int x, int y, int w, int h, Color c) {
    const int x1=std::max(0,x), x2=std::min(kWidth,x+w);
    for (int j=std::max(0,y); j<std::min(kHeight,y+h); ++j)
        for (int i=x1; i<x2; ++i) pixels_[j*kWidth+i]=c;
}
void Canvas::frame(int x,int y,int w,int h,Color c) {
    rect(x,y,w,1,c);rect(x,y+h-1,w,1,c);rect(x,y,1,h,c);rect(x+w-1,y,1,h,c);
}
void Canvas::line(int x0,int y0,int x1,int y1,Color c) {
    const int dx=std::abs(x1-x0), sx=x0<x1?1:-1, dy=-std::abs(y1-y0), sy=y0<y1?1:-1;
    int err=dx+dy;
    for (;;) {
        pixel(x0,y0,c); if (x0==x1 && y0==y1) break;
        const int e=2*err; if(e>=dy){err+=dy;x0+=sx;} if(e<=dx){err+=dx;y0+=sy;}
    }
}
void Canvas::ellipse(int cx,int cy,int rx,int ry,Color c) {
    if (rx<1 || ry<1) { pixel(cx,cy,c);return; }
    for(int y=-ry;y<=ry;++y) for(int x=-rx;x<=rx;++x)
        if(x*x*ry*ry+y*y*rx*rx<=rx*rx*ry*ry) pixel(cx+x,cy+y,c);
}
void Canvas::triangle(int x,int y,int w,int h,Color c) {
    for(int j=0;j<h;++j){const int half=(w*j)/(2*h);rect(x-half,y+j,2*half+1,1,c);}
}
void Canvas::text(int x,int y,const char* value,Color c,int scale) {
    for(;*value;++value,x+=4*scale) {
        const uint16_t bits=glyph(*value);
        for(int row=0;row<5;++row) for(int col=0;col<3;++col)
            if(bits&(1u<<(14-row*3-col))) rect(x+col*scale,y+row*scale,scale,scale,c);
    }
}
void Canvas::centered(int y,const char* v,Color c,int scale) { text((kWidth-(int(std::strlen(v))*4-1)*scale)/2,y,v,c,scale); }
}
