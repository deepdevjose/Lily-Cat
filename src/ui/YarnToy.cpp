#include "YarnToy.h"
#include <algorithm>
#include <cstdlib>
namespace pet {
void YarnToy::cancel(){captured_=candidate_=down_=false;vx_=vy_=0;reward_=false;}
void YarnToy::award(uint32_t now){if(!awarded_||elapsed(now,rewardAt_)>=1400){reward_=true;awarded_=true;rewardAt_=now;}}
void YarnToy::input(TouchSample s,uint32_t now){
    if(!s.valid || (s.down&&(s.point.x<0||s.point.x>=222||s.point.y<0||s.point.y>=480))){cancel();return;}
    if(s.down&&!down_){
        consumed_=false;const Point p=position();
        candidate_=std::abs(int(p.x)-s.point.x)<=28&&std::abs(int(p.y)-s.point.y)<=28;
        candidateAt_=now;offset_={int16_t(p.x-s.point.x),int16_t(p.y-s.point.y)};
        lastFinger_=s.point;movedAt_=now;
    }
    if(s.down&&candidate_&&!captured_&&elapsed(now,candidateAt_)>=16){captured_=consumed_=true;vx_=vy_=0;award(now);}
    if(s.down&&captured_){
        const uint32_t dt=std::max<uint32_t>(1,elapsed(now,movedAt_));
        const int nx=std::clamp(int(s.point.x)+offset_.x,18,204),ny=std::clamp(int(s.point.y)+offset_.y,48,400);
        if(s.point.x!=lastFinger_.x||s.point.y!=lastFinger_.y){
            vx_=std::clamp<int32_t>(int32_t((nx*256-x_)*16/int(dt)),-2304,2304);
            vy_=std::clamp<int32_t>(int32_t((ny*256-y_)*16/int(dt)),-2304,2304);movedAt_=now;lastFinger_=s.point;
            if(std::abs(nx-position().x)+std::abs(ny-position().y)>2)award(now);
        }
        x_=nx*256;y_=ny*256;
    }
    if(!s.down&&down_){if(elapsed(now,movedAt_)>100)vx_=vy_=0;captured_=candidate_=false;}
    down_=s.down;
}
void YarnToy::tick(uint32_t now){
    if(!started_){started_=true;tickAt_=trailAt_=now;trail_.fill(position());}
    if(elapsed(now,trailAt_)>=45){for(size_t i=trail_.size()-1;i>0;--i)trail_[i]=trail_[i-1];trail_[0]=position();trailAt_=now;}
    const uint32_t steps=std::min<uint32_t>(4,elapsed(now,tickAt_)/16);
    if(!steps)return;
    tickAt_=now;
    if(captured_)return;
    for(uint32_t i=0;i<steps;++i){
        x_+=vx_;y_+=vy_;vx_=vx_*246/256;vy_=vy_*246/256;
        if(x_<18*256){x_=18*256;vx_=-vx_*3/4;}if(x_>204*256){x_=204*256;vx_=-vx_*3/4;}
        if(y_<48*256){y_=48*256;vy_=-vy_*3/4;}if(y_>400*256){y_=400*256;vy_=-vy_*3/4;}
        if(std::abs(vx_)<8)vx_=0;
        if(std::abs(vy_)<8)vy_=0;
    }
}
}
