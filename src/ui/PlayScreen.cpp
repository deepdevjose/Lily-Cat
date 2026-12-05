#include "Screens.h"
#include "animation/SpriteRenderer.h"
#include <algorithm>
#include <cstdlib>
#include <cstdio>
namespace pet {
bool PlayScreen::takeReward(uint32_t now){
    if(!toy_.takeReward())return false;
    combo_=hasHit_&&elapsed(now,hitAt_)<2500?std::min<uint16_t>(9,combo_+1):1;
    score_=std::min<uint16_t>(9999,score_+combo_);hitAt_=now;hasHit_=true;return true;
}
void PlayScreen::draw(Canvas& c,const UiModel&,const CatPose& base,uint32_t now) const {
    c.centered(23,"GATO'S PLAYGROUND",Lavender);
    char text[28];std::snprintf(text,sizeof(text),"SCORE %u",unsigned(score_));c.centered(36,text,Cyan);
    // Full playfield: only the fixed status and navigation bars are excluded.
    for(int i=0;i<18;++i)c.pixel(5+(i*37)%100,50+(i*29)%143,Purple);
    CatPose pose=base;const Point t=toy_.position();
    pose.gaze=t.x<90?-2:t.x>130?2:0;pose.gazeY=t.y<220?-2:t.y>300?2:0;
    if(toy_.dragging()){pose.headTilt=t.x<110?-1:1;pose.ear=1;}
    if(toy_.dragging()&&t.y>220&&t.y<350)pose.paw=t.x<110?-1:1;
    const int catX=54+std::clamp((int(t.x)-110)/18,-5,5);
    c.ellipse(55,166,40,5,Purple);SpriteRenderer::cat(c,catX,161,pose);
    const auto& trail=toy_.trail();
    for(int i=7;i>1;--i){const auto p=trail[size_t(i)];c.rect(p.x/2,p.y/2,1,1,i>4?Purple:PinkDark);}
    const int x=t.x/2,y=t.y/2;
    if(toy_.dragging()){
        c.ellipse(x,y,11,11,Purple);c.frame(x-10,y-10,21,21,Lavender);
        const int pulse=(now/150)%2;c.pixel(x-13-pulse,y,Cyan);c.pixel(x+13+pulse,y,Cyan);
    }
    c.ellipse(x,y,8,8,PinkDark);c.ellipse(x-1,y-1,6,6,Pink);
    const int spin=int(now/90)%3;
    c.line(x-4,y-4+spin,x+4,y+3-spin,Rose);c.line(x-2,y-6,x+5,y+1,Rose);
    c.line(x+5,y+4,x+10,y+5,PinkDark);
    if(hasHit_&&elapsed(now,hitAt_)<800){
        std::snprintf(text,sizeof(text),"+%u",unsigned(combo_));
        c.text(std::clamp(x-3,2,93),std::max(48,y-15-int(elapsed(now,hitAt_)/140)),text,Gold);
    }
    if(!toy_.dragging()&&(!hasHit_||elapsed(now,hitAt_)>2000))c.centered(201,"GRAB - DRAG - THROW",Muted);
    else if(combo_>1){std::snprintf(text,sizeof(text),"COMBO X%u",unsigned(combo_));c.centered(201,text,Gold);}
}
}
