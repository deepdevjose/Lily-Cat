#include "SpriteRenderer.h"
namespace pet {
void SpriteRenderer::paw(Canvas& c,int x,int y,Color color) {
    c.ellipse(x,y+3,3,2,color);c.rect(x-5,y-2,2,3,color);c.rect(x-2,y-4,2,3,color);
    c.rect(x+1,y-4,2,3,color);c.rect(x+4,y-2,2,3,color);
}
void SpriteRenderer::heart(Canvas& c,int x,int y,Color color) {
    c.rect(x-3,y-2,3,2,color);c.rect(x+1,y-2,3,2,color);
    c.rect(x-4,y,9,2,color);c.rect(x-3,y+2,7,2,color);c.rect(x-1,y+4,3,1,color);c.pixel(x,y+5,color);
}
void SpriteRenderer::cat(Canvas& c,int x,int y,const CatPose& p) {
    // Every pose occupies the same 88x92 logical canvas. y is the foot baseline.
    x+=p.lean;
    const int body=y+p.bodyY, head=y-49+p.headY;
    c.ellipse(x, y+2, 33, 4, Shadow);c.ellipse(x,y+3,23,2,Purple);
    // Curled tail, segmented so a two-pixel sway changes the silhouette.
    c.ellipse(x+26,body-10,11,6,Ink);c.ellipse(x+32+p.tail,body-19,6,10,Ink);
    c.ellipse(x+35+p.tail,body-30,4,7,Ink);c.ellipse(x+35+p.tail,body-31,2,5,FurLight);
    c.ellipse(x+30,body-12,7,3,FurLight);
    c.ellipse(x,body-18,20,21,Ink);c.ellipse(x,body-19,17,19,Fur);
    c.ellipse(x-7,body-20,7,16,FurLight);c.ellipse(x+5,body-19,8,16,Fur);
    c.ellipse(x-12,body-3,8,4,Ink);c.ellipse(x+9,body-3,8,4,Ink);
    c.rect(x-14,body-4,5,2,FurLight);c.rect(x+5,body-4,5,2,FurLight);
    c.line(x-4,body-18,x-4,body-3,Ink);c.line(x+4,body-16,x+4,body-3,Ink);
    // Ears are backed by the outline, then filled with stepped pink triangles.
    const int left=head-28-p.ear, right=head-28+p.ear+p.headTilt;
    c.triangle(x-23,left,27,29,Ink);c.triangle(x+22,right,27,29,Ink);
    c.triangle(x-23,left+4,19,23,FurLight);c.triangle(x+22,right+4,19,23,FurLight);
    c.triangle(x-23,left+8,12,17,PinkDark);c.triangle(x+22,right+8,12,17,PinkDark);
    c.triangle(x-23,left+10,7,13,Pink);c.triangle(x+22,right+10,7,13,Pink);
    c.ellipse(x,head,34,26,Ink);c.rect(x-35,head+5,70,8,Ink);
    c.ellipse(x,head-1,31,24,FurLight);c.ellipse(x,head+4,31,19,Fur);
    c.rect(x-31,head+7,62,5,Fur);c.rect(x-34,head+11,5,3,Ink);c.rect(x+29,head+11,5,3,Ink);
    c.ellipse(x-11,head-15,10,4,FurGlow);c.rect(x+6,head-17,12,3,FurGlow);
    c.rect(x-21,head-20,6,2,FurLight);c.rect(x+19,head-18,5,2,FurLight);
    c.rect(x-4,head-24,7,2,Ink);c.rect(x+1,head-26,5,3,Ink);
    // Curiosity tilts the eyes and muzzle together, one grid step per side.
    for(int side=-1;side<=1;side+=2) {
        const int ex=x+side*15, ey=head+2+side*p.headTilt+p.gazeY;
        if(p.eyes==0 || p.eyes==1 || (p.wink&&side<0)) {
            c.line(ex-5,ey,ex-2,ey-2,CyanDark);c.line(ex-2,ey-2,ex+2,ey-2,Cyan);
            c.line(ex+2,ey-2,ex+5,ey,CyanDark);
        } else {
            const int ry=p.eyes==4?10:p.eyes==2?5:8;
            c.ellipse(ex,ey,8,ry+2,Ink);c.ellipse(ex,ey,6,ry,CyanDark);
            c.ellipse(ex+side,ey+1,5,ry-1,Cyan);c.rect(ex+p.gaze-1,ey-ry+1,4,ry*2-2,Ink);
            c.rect(ex-3,ey-ry+2,3,3,Ice);c.rect(ex+3,ey+3,2,2,White);
            c.pixel(ex-5,ey+3,Ice);
            if(p.eyes==2) c.line(ex-7,ey-5,ex+6,ey-1,Ink);
        }
    }
    c.rect(x-3,head+11,6,2,PinkDark);c.rect(x-2,head+11,4,2,Pink);c.pixel(x,head+13,Rose);
    c.line(x,head+14,x,head+16,Ink);c.line(x,head+16,x-3,head+18,Ink);c.line(x,head+16,x+3,head+18,Ink);
    if(p.mouth){c.ellipse(x,head+18,3,1+p.mouth,Ink);c.rect(x-1,head+18+p.mouth,3,1,PinkDark);}
    if(p.state==PetState::SURPRISED) c.ellipse(x,head+18,2,3,Ink);
    if(p.tongue) { c.rect(x,head+17,4,3,Pink);c.rect(x+1,head+20,2,1,Rose); }
    c.line(x-27,head+10,x-21,head+12,FurGlow);c.line(x+22,head+12,x+28,head+10,FurGlow);
    // Collar and metal bell retain their small, bright read at native resolution.
    c.rect(x-13,head+24,26,2,PinkDark);c.rect(x-10,head+26,20,1,Pink);
    c.ellipse(x,head+28,4,4,GoldDark);c.ellipse(x,head+28,3,3,Gold);
    c.rect(x-1,head+26,2,2,Cream);c.rect(x-1,head+30,2,1,Ink);
    if(p.state==PetState::SLEEPING) {
        c.text(x+26,head-23-p.particle,"Z",Lavender);c.text(x+33,head-35-p.particle,"Z",Muted);
    } else if(p.state==PetState::HAPPY || p.state==PetState::LOVE) {
        heart(c,x+31,head-29-p.particle/2,Pink);
        c.pixel(x-34,head-24,Gold);c.line(x-36,head-26,x-36,head-22,Gold);
    } else if(p.state==PetState::CURIOUS) c.text(x+34,head-27,"?",Cream,2);
    else if(p.state==PetState::SURPRISED) { c.text(x-39,head-27,"!",Cyan,2);c.text(x+34,head-27,"!",Cyan,2); }
    else if(p.state==PetState::ANGRY) { c.line(x+27,head-28,x+31,head-24,Pink);c.line(x+31,head-28,x+27,head-24,Pink); }
    if(p.paw){
        const int px=x+p.paw*18,py=body-21;
        c.line(x+p.paw*12,body-9,px,py,Ink);
        c.ellipse(px,py,6,9,Ink);c.ellipse(px,py-1,4,6,FurLight);
        c.ellipse(px,py-3,2,3,PinkDark);c.pixel(px-2,py-7,Pink);c.pixel(px+2,py-7,Pink);
    }
    if(p.state==PetState::DANCE){
        c.text(x-38,head-22,"+",Cyan);c.text(x+35,head-16,"+",Pink);
        c.rect(x-33,head-29,2,3,Gold);c.rect(x+36,head-30,2,3,Lavender);
    }
}
}
