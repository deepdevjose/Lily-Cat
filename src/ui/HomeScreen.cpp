#include "Screens.h"
#include "animation/SpriteRenderer.h"
namespace pet {
void drawHome(Canvas& c,const UiModel& m,const CatPose& pose,uint32_t now) {
    c.centered(23,"LILYGO PET",Lavender);c.centered(36,"gato",White,2);
    // Original night garden: sparse stars, offset pixel moon, distant gate.
    c.rect(4,57,103,119,Deep);
    for(int i=0;i<42;++i) {
        const int x=8+(i*37)%95,y=62+(i*23)%103;
        c.pixel(x,y,(i%7==0 && (now/900)%3==0)?Lavender:Haze);
        if(i%9==0)c.pixel(x+1,y,Haze);
    }
    c.ellipse(84,77,13,13,Haze);c.ellipse(84,77,10,10,Lavender);
    c.ellipse(82,75,9,9,Cream);c.rect(76,72,3,2,Rose);c.rect(85,79,5,2,Rose);
    c.rect(25,86,4,61,Purple);c.rect(83,86,4,61,Purple);
    c.rect(19,84,74,3,Haze);c.rect(22,88,68,2,Purple);c.rect(25,97,62,3,Purple);
    c.rect(6,163,99,11,Night);c.ellipse(55,169,39,6,Purple);c.ellipse(55,170,32,3,Haze);
    // Tiny petals stay peripheral to the cat.
    for(int i=0;i<14;++i) {const int x=6+(i*47)%99,y=103+(i*31)%69;c.rect(x,y,2,1,i%3?Haze:PinkDark);}
    SpriteRenderer::cat(c,54,165,pose);
    c.centered(181,stateName(m.state),Cyan);
    c.text(8,195,"JOY",Muted);c.rect(22,195,27,3,Panel);c.rect(22,195,27*m.data.happiness/100,3,Pink);
    c.text(58,195,"ENG",Muted);c.rect(73,195,28,3,Panel);c.rect(73,195,28*m.data.energy/100,3,Gold);
    c.centered(203,"PET / STROKE / HOLD",Muted);
    if(!m.touchReady)c.centered(203,"TOUCH UNAVAILABLE",Pink);
}
}
