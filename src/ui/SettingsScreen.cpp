#include "Screens.h"
#include <cstdio>
namespace pet {
void drawSettings(Canvas& c,const UiModel& m) {
    c.centered(25,"SETTINGS",White);
    c.rect(7,43,97,25,Panel);c.text(12,49,"BRIGHTNESS - / +",Lavender);
    char s[40];std::snprintf(s,sizeof(s),"LEVEL %u / 16",unsigned(m.data.brightness));c.text(12,59,s,White);
    c.rect(7,73,97,22,Panel);c.text(12,78,"AUTONOMOUS",Lavender);c.text(12,87,m.data.autonomous?"ON  -  TAP TO CHANGE":"OFF -  TAP TO CHANGE",Muted);
    c.rect(7,100,97,22,Panel);c.text(12,105,"TOUCH DIAGNOSTICS",Lavender);c.text(12,114,m.diagnostics?"ON - TAP TO CLOSE":"OFF - TAP TO OPEN",Muted);
    c.rect(7,127,97,25,Panel);c.text(12,133,"PET STORAGE",Lavender);
    switch(m.storage) {
    case StorageHealth::Ready:c.text(12,143,"READY",Green);break;
    case StorageHealth::Recovered:c.text(12,143,"BACKUP RECOVERED",Gold);break;
    case StorageHealth::Unformatted:c.text(12,143,"HOLD TO FORMAT 1MB",Gold);break;
    case StorageHealth::Corrupt:c.text(12,143,"CORRUPT - NOT SAVING",Pink);break;
    case StorageHealth::IoError:c.text(12,143,"WRITE ERROR",Pink);break;
    }
    if(m.diagnostics) {
        std::snprintf(s,sizeof(s),"RAW %d %d",int(m.raw.x),int(m.raw.y));c.text(8,160,s,Cyan);
        std::snprintf(s,sizeof(s),"LCD %d %d",int(m.mapped.x),int(m.mapped.y));c.text(8,171,s,White);
        std::snprintf(s,sizeof(s),"FRAME %lu US",static_cast<unsigned long>(m.frameMicros));c.text(8,183,s,Muted);
        std::snprintf(s,sizeof(s),"MISSED %lu",static_cast<unsigned long>(m.missedFrames));c.text(8,195,s,Muted);
    } else {
        c.text(12,163,"RP2350 / 30 FPS",Muted);c.text(12,175,"ESP32-C6 OFFLINE",Muted);
        c.text(12,187,"TIME: UPTIME ONLY",Muted);c.text(12,199,"LILYGO PET 1.1",Lavender);
    }
}
}
