#include "Board.h"
#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
namespace pet {
bool Board::begin() {
    SPI.setRX(pins::Miso);SPI.setTX(pins::Mosi);SPI.setSCK(pins::Sck);
    pinMode(pins::LcdCs,OUTPUT);digitalWrite(pins::LcdCs,HIGH);
    pinMode(pins::SdCs,OUTPUT);digitalWrite(pins::SdCs,HIGH);
    Wire.setSDA(pins::Sda);Wire.setSCL(pins::Scl);Wire.begin();Wire.setTimeout(3);
    delay(50); // Boot-only hardware settling, following factory sequence.
    if(!io_.init(Wire,pins::Sda,pins::Scl,pins::ExpanderAddress))return false;
    // Official PORT0=0x00 also drives the touch IRQ; preserve bits 4..7 as inputs.
    if(io_.writePort(ExtensionIOXL9555::PORT0,0x05)!=0 || io_.configPort(ExtensionIOXL9555::PORT0,0xf0)!=0)return false;
    delay(50);
    io_.digitalWrite(pins::LcdReset,LOW);delay(100);io_.digitalWrite(pins::LcdReset,HIGH);
    io_.digitalWrite(pins::TouchReset,LOW);delay(100);io_.digitalWrite(pins::TouchReset,HIGH);
    io_.digitalWrite(pins::Backlight,LOW);delay(500);
    // C6 remains in reset. Neither its firmware nor its flash is touched.
    return io_.readConfig(ExtensionIOXL9555::PORT0)==0xf0;
}
bool Board::brightness(uint8_t value) {
    if(value<1||value>16)return false;
    if(value==level_)return true;
    // Manufacturer's 16-level pulse protocol; reset is rare and not animation timing.
    if(level_==0) {
        io_.digitalWrite(pins::Backlight,LOW);delay(3);
        io_.digitalWrite(pins::Backlight,HIGH);delayMicroseconds(30);level_=16;
    }
    const uint8_t count=uint8_t((16+level_-value)%16);
    for(uint8_t i=0;i<count;++i){io_.digitalWrite(pins::Backlight,LOW);io_.digitalWrite(pins::Backlight,HIGH);}
    level_=value;
    return io_.readConfig(ExtensionIOXL9555::PORT0)==0xf0;
}
}
