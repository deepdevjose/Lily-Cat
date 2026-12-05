#include "DisplayController.h"
namespace pet {
bool DisplayController::begin() {
    tft_.begin();tft_.setRotation(0);tft_.setSwapBytes(true);
    // ST7796 has no reliable panel-presence probe in the supplied SPI driver.
    return tft_.width()==222 && tft_.height()==480;
}
void DisplayController::present(const Canvas& c) {
    for(int y=0;y<kHeight;y+=kBandRows) {
        const auto r=dirtyBand(c,previous_.data(),y,first_);if(r.w<=0)continue;
        size_t i=0;
        for(int row=0;row<r.h;++row) {
            for(int repeat=0;repeat<2;++repeat)for(int x=r.x;x<r.x+r.w;++x) {
                const uint16_t color=kPalette[c.at(x,y+row)];transfer_[i++]=color;transfer_[i++]=color;
            }
            for(int x=r.x;x<r.x+r.w;++x)previous_[(y+row)*kWidth+x]=c.at(x,y+row);
        }
        tft_.pushImage(r.x*2,r.y*2,r.w*2,r.h*2,transfer_.data());
    }
    first_=false;
}
void DisplayController::diagnosticPattern() {
    tft_.fillScreen(TFT_BLACK);tft_.fillRect(0,0,74,80,TFT_RED);tft_.fillRect(74,0,74,80,TFT_GREEN);
    tft_.fillRect(148,0,74,80,TFT_BLUE);tft_.drawRect(0,0,222,480,TFT_WHITE);
    tft_.setTextColor(TFT_WHITE,TFT_BLACK);tft_.drawString("TOP 222 x 480",22,100,2);
    tft_.drawString("BOTTOM",65,450,2);first_=true;
}
}
