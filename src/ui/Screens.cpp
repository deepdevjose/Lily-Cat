#include "Screens.h"
#include "animation/SpriteRenderer.h"
#include <cstdio>
namespace pet {
void drawChrome(Canvas& c,const UiModel& m) {
    c.rect(0,0,111,15,Night);c.rect(6,14,99,1,Purple);
    char text[24];
    std::snprintf(text,sizeof(text),"UP %02lu:%02lu",static_cast<unsigned long>(m.uptimeSeconds/3600),static_cast<unsigned long>((m.uptimeSeconds/60)%60));
    c.text(7,5,text,Muted);
    c.rect(93,4,7,6,Edge);c.line(92,10,101,3,Muted); // Connectivity deliberately offline.
    c.rect(0,210,111,30,Night);c.rect(5,210,101,1,Purple);
    constexpr const char* names[]={"PET","STATS","PLAY","SET"};
    for(int i=0;i<4;++i) {
        const int x=i*27+2;
        const bool active=int(m.screen)==i;
        c.rect(x,214,25,24,active?Purple:Panel);
        c.rect(x+2,214,21,1,active?Lavender:Edge);
        const Color col=active?White:Muted;
        if(i==0) SpriteRenderer::paw(c,x+12,221,col);
        if(i==1) { c.rect(x+6,219,3,7,col);c.rect(x+11,216,3,10,col);c.rect(x+16,221,3,5,col); }
        if(i==2) { c.rect(x+5,219,15,6,col);c.rect(x+7,217,11,10,col);c.rect(x+8,220,3,1,Panel);c.rect(x+9,219,1,3,Panel);c.pixel(x+16,220,Panel); }
        if(i==3) { c.frame(x+8,218,9,8,col);c.rect(x+10,216,5,12,col);c.rect(x+6,220,13,4,col);c.rect(x+11,220,3,4,Panel); }
        c.text(x+(25-(int(__builtin_strlen(names[i]))*4-1))/2,231,names[i],col);
    }
}
void drawMeter(Canvas& c,int y,const char* label,uint8_t value,Color col) {
    c.text(10,y,label,Muted);char s[8];std::snprintf(s,sizeof(s),"%u",unsigned(value));
    c.text(89,y,s,col);c.rect(10,y+9,91,5,Panel);c.rect(10,y+9,91*value/100,5,col);
    c.rect(10,y+9,91,1,Edge);
}
void UiRenderer::render(Canvas& c,const UiModel& m,const CatPose& pose,const PlayScreen& play,uint32_t now) {
    if(last_!=m.screen) { last_=m.screen;transitionAt_=now; }
    c.clear(Night);
    switch(m.screen) {
    case Screen::Pet: drawHome(c,m,pose,now);break;
    case Screen::Status: drawStatus(c,m);break;
    case Screen::Play: play.draw(c,m,pose,now);break;
    case Screen::Settings: drawSettings(c,m);break;
    }
    if(m.showAffection && elapsed(now,m.affectionAt)<950 && m.screen==Screen::Pet){
        const int rise=int(elapsed(now,m.affectionAt)/65);
        for(int i=0;i<3;++i)SpriteRenderer::heart(c,m.affectionPoint.x/2+(i-1)*12,m.affectionPoint.y/2-12-rise-i*4,i==1?Rose:Pink);
    }
    drawChrome(c,m);
    if(transitionAt_ && elapsed(now,transitionAt_)<160) {
        const int width=111-int(elapsed(now,transitionAt_))*111/160;
        c.rect(111-width,15,width,2,Lavender);
    }
    if(m.diagnostics && m.touchDown) {
        const int x=m.mapped.x/2,y=m.mapped.y/2;
        c.line(x-6,y,x+6,y,Gold);c.line(x,y-6,x,y+6,Gold);
    }
}
}
