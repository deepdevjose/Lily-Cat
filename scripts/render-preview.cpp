#include "ui/Screens.h"
#include <cstdio>
using namespace pet;
static void save(const Canvas& c,const char* path){FILE* f=std::fopen(path,"wb");std::fprintf(f,"P6\n222 480\n255\n");for(int y=0;y<480;++y)for(int x=0;x<222;++x){auto v=kPalette[c.at(x/2,y/2)];unsigned char rgb[]={static_cast<unsigned char>(((v>>11)&31)*255/31),static_cast<unsigned char>(((v>>5)&63)*255/63),static_cast<unsigned char>((v&31)*255/31)};std::fwrite(rgb,1,3,f);}std::fclose(f);}
int main(){
 Canvas c;UiModel m;m.touchReady=true;UiRenderer ui;PlayScreen play;AnimationEngine a;
 ui.render(c,m,a.pose(PetState::IDLE,0,2000),play,2000);save(c,"artifacts/home.ppm");
 m.screen=Screen::Play;play.input({true,{110,374}},2100);play.input({true,{110,374}},2120);
 play.input({true,{185,190}},2200);play.takeReward(2200);play.tick(2200);
 ui.render(c,m,a.pose(PetState::POUNCE,300,2300),play,2300);save(c,"artifacts/play.ppm");
 for(int state=0;state<int(PetState::COUNT);++state){
  m.screen=Screen::Pet;m.state=PetState(state);
  for(uint32_t age=0;age<=1200;age+=33)ui.render(c,m,a.pose(m.state,age,3000+age),play,3000+age);
  char name[64];std::snprintf(name,sizeof(name),"artifacts/state-%02d.ppm",state);save(c,name);
 }
}
