#pragma once
#include <array>
#include <cstdint>

namespace pet {
constexpr int kWidth = 111, kHeight = 240;
enum Color : uint8_t {
    Night, Deep, Purple, Haze, Panel, Edge, Muted, Lavender, White,
    Ink, Fur, FurLight, FurGlow, CyanDark, Cyan, Ice, PinkDark, Pink,
    Rose, GoldDark, Gold, Cream, Green, Shadow, Count
};
constexpr std::array<uint16_t, Count> kPalette = {
    0x0843,0x1085,0x212b,0x316f,0x18c8,0x39d0,0x8435,0xc51d,0xefbf,
    0x0001,0x0843,0x18c6,0x296a,0x0250,0x167c,0x9fff,0x824f,0xf3d7,
    0xf5bb,0x9305,0xfde9,0xffb7,0x5e58,0x0002
};
class Canvas {
public:
    void clear(Color c);
    void pixel(int x, int y, Color c);
    uint8_t at(int x, int y) const { return pixels_[y*kWidth+x]; }
    void rect(int x, int y, int w, int h, Color c);
    void frame(int x, int y, int w, int h, Color c);
    void line(int x0, int y0, int x1, int y1, Color c);
    void ellipse(int cx, int cy, int rx, int ry, Color c);
    void triangle(int x, int y, int w, int h, Color c);
    void text(int x, int y, const char* value, Color c, int scale = 1);
    void centered(int y, const char* value, Color c, int scale = 1);
    const uint8_t* data() const { return pixels_.data(); }
private:
    std::array<uint8_t, kWidth*kHeight> pixels_{};
};
}
