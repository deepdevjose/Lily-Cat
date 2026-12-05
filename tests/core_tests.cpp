#include "input/GestureRecognizer.h"
#include "input/TouchMapping.h"
#include "storage/PetRecord.h"
#include "pet/PetEngine.h"
#include "animation/AnimationEngine.h"
#include "ui/Screens.h"
#include "display/DirtyRegion.h"
#include <cassert>
#include <cstdio>
using namespace pet;
int main(){
 Point p;assert(mapTouch({0,0},p)&&p.x==0);assert(mapTouch({221,479},p));assert(!mapTouch({222,0},p));
 GestureRecognizer g;assert(g.update({true,{100,220}},0).type==GestureType::NONE);
 assert(g.update({true,{100,220}},21).type==GestureType::DOWN);
 g.update({false,{}},80);assert(g.update({false,{}},101).type==GestureType::TAP);
 g.update({true,{100,220}},180);g.update({true,{100,220}},201);g.update({false,{}},240);
 assert(g.update({false,{}},261).type==GestureType::DOUBLE_TAP);
 g.cancel();g.update({true,{100,220}},0);g.update({true,{100,220}},21);
 assert(g.update({true,{100,220}},680).type==GestureType::LONG_PRESS);
 g.update({false,{}},700);assert(g.update({false,{}},721).type==GestureType::NONE);
 g.cancel();g.update({true,{10,220}},0);g.update({true,{10,220}},21);g.update({true,{100,220}},50);g.update({false,{}},80);
 assert(g.update({false,{}},101).type==GestureType::SWIPE);
 g.cancel();g.update({true,{100,220}},0);g.update({true,{100,220}},21);g.update({false,{},false},40);
 assert(g.update({false,{}},70).type==GestureType::NONE);
 PetData d;d.livedSeconds=123456789;d.lastInteractionSeconds=1234;uint32_t generation=0;PetData decoded;
 const auto record=encodeRecord(d,42);assert(decodeRecord(record,decoded,generation)&&generation==42&&decoded.livedSeconds==d.livedSeconds);
 for(size_t i=0;i<record.size();++i)for(int bit=0;bit<8;++bit){auto r=record;r[i]^=1<<bit;assert(!decodeRecord(r,decoded,generation));}
 assert(newerGeneration(0,0xffffffffu));
 PetEngine engine;engine.begin(PetData{},0xfffffff0);engine.tick(1000);assert(engine.personality().data().livedSeconds==1);
 engine.interact(GestureType::TAP,1001);assert(engine.state()==PetState::HAPPY);
 engine.tick(93000);assert(engine.state()==PetState::SLEEPING);
 engine.interact(GestureType::DOUBLE_TAP,93001);assert(engine.state()==PetState::SURPRISED);
 // A captured ball follows both axes for arbitrarily long holds, with no swipe timeout.
 YarnToy toy;toy.tick(0);toy.input({true,{110,374}},0);assert(!toy.dragging());
 toy.input({true,{110,374}},16);assert(toy.dragging()&&toy.consumedStroke()&&toy.takeReward());
 toy.input({true,{35,70}},64);assert(toy.position().x==35&&toy.position().y==70);
 toy.input({true,{0,0}},7000);assert(toy.dragging()&&toy.position().x==18&&toy.position().y==48);
 toy.input({true,{221,479}},7016);assert(toy.dragging()&&toy.position().x==204&&toy.position().y==400);
 toy.input({false,{}},7024);assert(!toy.dragging()&&toy.consumedStroke());
 for(uint32_t t=7040;t<10000;t+=16){toy.tick(t);const auto b=toy.position();assert(b.x>=18&&b.x<=204&&b.y>=48&&b.y<=400);}
 const auto still=toy.position();toy.input({true,still},11000);toy.input({true,still},11020);assert(toy.dragging());
 toy.input({false,{},false},11040);assert(!toy.dragging());const auto canceled=toy.position();toy.tick(11100);assert(toy.position().x==canceled.x&&toy.position().y==canceled.y);
 toy.input({true,{0,0}},11200);toy.input({true,{0,0}},11220);assert(!toy.dragging()&&!toy.consumedStroke());
 YarnToy fling;fling.tick(0);fling.input({true,{110,374}},0);fling.input({true,{110,374}},20);
 fling.input({true,{126,350}},36);fling.input({false,{}},40);const auto released=fling.position();fling.tick(56);
 assert(fling.position().x>released.x&&fling.position().y<released.y);
 YarnToy offsetToy;offsetToy.input({true,{118,380}},0);offsetToy.input({true,{118,380}},20);
 assert(offsetToy.position().x==110&&offsetToy.position().y==374);
 offsetToy.input({true,{138,400}},40);assert(offsetToy.position().x==130&&offsetToy.position().y==394);
 YarnToy wrapToy;wrapToy.input({true,{110,374}},0xfffffff0u);wrapToy.input({true,{110,374}},10);assert(wrapToy.dragging());
 PlayScreen scoring;scoring.input({true,{110,374}},100);scoring.input({true,{110,374}},120);assert(scoring.takeReward(120)&&scoring.score()==1);
 scoring.input({true,{120,330}},220);assert(!scoring.takeReward(220));
 scoring.input({true,{130,310}},1600);assert(scoring.takeReward(1600)&&scoring.score()==3);
 engine.react(PetState::LOVE,94000);assert(engine.state()==PetState::LOVE);
 engine.toyActivity(95000,true);assert(engine.state()==PetState::POUNCE);
 Canvas c;UiRenderer renderer;UiModel model;PlayScreen play;AnimationEngine anim;
 std::array<uint8_t,kWidth*kHeight> previous{};
 for(int state=0;state<int(PetState::COUNT);++state)for(int screen=0;screen<4;++screen){model.screen=Screen(screen);model.state=PetState(state);
 renderer.render(c,model,anim.pose(model.state,1200,12000+state*100),play,12000);
 for(int y=0;y<kHeight;y+=kBandRows){auto r=dirtyBand(c,previous.data(),y,false);if(r.w>0)for(int j=y;j<y+r.h;++j)for(int x=r.x;x<r.x+r.w;++x)previous[j*kWidth+x]=c.at(x,j);}
 for(int y=0;y<kHeight;++y)for(int x=0;x<kWidth;++x)assert(previous[y*kWidth+x]==c.at(x,y)&&c.at(x,y)<Count);
 }
 puts("PASS: gestures, drag capture, 2D movement, long drags, bounds, fling, cancellation, combos, clock rollover, CRC, personality and all 14 animation states");
}
