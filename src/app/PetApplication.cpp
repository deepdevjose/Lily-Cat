#include "PetApplication.h"
#include <Arduino.h>
#include <algorithm>
#include <cstdlib>
namespace pet {
void PetApplication::begin() {
    Serial.begin(115200);
    if(!board_.begin()){Serial.println("FATAL: XL9535 initialization failed");return;}
    if(!display_.begin()){Serial.println("FATAL: LCD dimensions invalid");return;}
    PetData data{};storage_.begin(data,millis());pet_.begin(data,millis());
    model_.data=data;model_.storage=storage_.health();
    renderer_.render(canvas_,model_,animation_.pose(pet_.state(),0,millis()),play_,millis());display_.present(canvas_);
    board_.brightness(data.brightness);
    model_.touchReady=touch_.begin();ready_=true;frameAt_=micros();
    Serial.printf("LILYGO PET v1.1 RP2350 boot: LCD configured 222x480, touch=%u storage=%u\n",model_.touchReady,unsigned(storage_.health()));
}
void PetApplication::tick() {
    if(!ready_)return;
    const uint32_t now=millis();
    if(elapsed(now,touchAt_)>=8){
        touchAt_=now;sample_=touch_.sample();model_.raw=touch_.raw();model_.mapped=sample_.point;model_.touchDown=sample_.down;
        if(model_.screen==Screen::Play)play_.input(sample_,now);
        const Gesture g=gestures_.update(sample_,now);
        const bool toyCaptured=model_.screen==Screen::Play&&play_.consumedStroke();
        auto hearts=[&](Point p){model_.affectionAt=now;model_.affectionPoint=p;model_.showAffection=true;};
        if(g.type==GestureType::DOWN){
            stroking_=model_.screen==Screen::Pet&&headContains(g.start);
            strokeLast_=g.start;strokeDistance_=0;strokeHandled_=false;
            if(stroking_)pet_.previewPet(now);
        }
        if(stroking_&&sample_.valid&&sample_.down&&headContains(sample_.point)){
            const Point p=sample_.point;
            strokeDistance_=uint16_t(std::min(200,int(strokeDistance_)+std::abs(int(p.x)-strokeLast_.x)+std::abs(int(p.y)-strokeLast_.y)));
            strokeLast_=p;
            if(strokeDistance_>=24&&elapsed(now,strokeAt_)>=550){
                pet_.interact(GestureType::TAP,now);pet_.react(PetState::LOVE,now,1600);
                strokeAt_=now;strokeDistance_=0;strokeHandled_=true;hearts(p);
            }
        }
        if(!sample_.valid||!sample_.down)stroking_=false;
        const bool action=g.type==GestureType::TAP||g.type==GestureType::DOUBLE_TAP||g.type==GestureType::LONG_PRESS||g.type==GestureType::SWIPE;
        if(action&&!toyCaptured){
            if(g.start.y>=424&&g.end.y>=424&&g.type==GestureType::TAP){
                play_.cancel();model_.screen=Screen(std::min(3,int(g.start.x)/54));gestures_.cancel();stroking_=false;
            }else if(model_.screen==Screen::Settings){
                auto& d=pet_.personality().settings();const int y=g.start.y/2;
                if(g.type==GestureType::TAP){
                    if(y>=43&&y<68){d.brightness=uint8_t(std::clamp(int(d.brightness)+(g.start.x<111?-1:1),1,16));board_.brightness(d.brightness);}
                    else if(y>=73&&y<95)d.autonomous=!d.autonomous;
                    else if(y>=100&&y<122)model_.diagnostics=!model_.diagnostics;
                }
                if(y>=127&&y<152&&g.type==GestureType::LONG_PRESS)storage_.provision(d,now);
            }else if(model_.screen==Screen::Pet&&!strokeHandled_){
                const bool head=headContains(g.start);
                const bool body=g.start.x>=52&&g.start.x<=164&&g.start.y>=306&&g.start.y<350;
                if(head||body){
                    pet_.interact(g.type,now);
                    if(g.type==GestureType::LONG_PRESS)pet_.react(head?PetState::LOVE:PetState::SLEEPING,now,head?3200:60000);
                    else if(body)pet_.react(g.type==GestureType::DOUBLE_TAP?PetState::DANCE:PetState::STRETCH,now);
                    hearts(g.start);
                }else if(g.type==GestureType::SWIPE)pet_.interact(g.type,now);
                else if(g.type==GestureType::DOUBLE_TAP&&g.start.y>110&&g.start.y<420)pet_.react(PetState::DANCE,now,4000);
            }else if(model_.screen==Screen::Play&&g.type==GestureType::DOUBLE_TAP)pet_.react(PetState::DANCE,now,2500);
        }
        if(model_.screen==Screen::Play){
            const bool reward=play_.takeReward(now);
            if(play_.dragging()||reward)pet_.toyActivity(now,reward);
        }
    }
    if(model_.screen==Screen::Play)play_.tick(now);
    pet_.tick(now);storage_.tick(pet_.personality().data(),now,sample_.down);
    const uint32_t us=micros();
    if(elapsed(us,frameAt_)>=33333){
        if(elapsed(us,frameAt_)>=66666)++model_.missedFrames;
        frameAt_=us;model_.data=pet_.personality().data();model_.state=pet_.state();model_.storage=storage_.health();
        model_.uptimeSeconds=now/1000;model_.score=play_.score();
        renderer_.render(canvas_,model_,animation_.pose(pet_.state(),pet_.stateAge(now),now),play_,now);display_.present(canvas_);
        model_.frameMicros=elapsed(micros(),us);
    }
    if(elapsed(now,logAt_)>=5000){logAt_=now;Serial.printf("PET v1.1 state=%s touch=%u ready=%u drag=%u score=%u frame_us=%lu missed=%lu storage=%u\n",stateName(pet_.state()),sample_.down,model_.touchReady,play_.dragging(),play_.score(),(unsigned long)model_.frameMicros,(unsigned long)model_.missedFrames,unsigned(model_.storage));}
}
}
