#include "Screens.h"
#include "animation/SpriteRenderer.h"
#include <cstdio>
namespace pet {
void drawStatus(Canvas& c,const UiModel& m) {
    c.centered(25,"GATO'S WORLD",White);SpriteRenderer::paw(c,55,46,Cyan);
    drawMeter(c,65,"HAPPINESS",m.data.happiness,Pink);
    drawMeter(c,93,"ENERGY",m.data.energy,Gold);
    drawMeter(c,121,"AFFECTION",m.data.affection,Cyan);
    c.frame(7,151,97,47,Edge);c.text(12,159,"TOGETHER",Lavender);
    char s[32];std::snprintf(s,sizeof(s),"%lu MINUTES",static_cast<unsigned long>(m.data.livedSeconds/60));c.text(12,170,s,White);
    c.text(12,184,"LAST TOUCH",Muted);
    std::snprintf(s,sizeof(s),"%lu M",static_cast<unsigned long>((m.data.livedSeconds-m.data.lastInteractionSeconds)/60));c.text(65,184,s,Cyan);
}
}
