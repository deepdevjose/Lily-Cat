#include "PetStorage.h"
#include <LittleFS.h>
#include <Arduino.h>
namespace pet {
namespace {
constexpr const char* paths[] = {"/pet-a.dat","/pet-b.dat"};
bool readSlot(uint8_t slot,PetRecord& r,PetData& data,uint32_t& generation) {
    File f=LittleFS.open(paths[slot],"r");if(!f)return false;
    if(f.size()!=kRecordSize){f.close();return false;}
    const size_t n=f.read(r.data(),r.size());f.close();return n==r.size()&&decodeRecord(r,data,generation);
}
}
bool PetStorage::begin(PetData& data,uint32_t now) {
    LittleFSConfig config;config.setAutoFormat(false);LittleFS.setConfig(config);
    mounted_=LittleFS.begin();lastWrite_=lastTouch_=now;
    if(!mounted_){health_=StorageHealth::Unformatted;return false;}
    PetRecord a{},b{};PetData da{},db{};uint32_t ga=0,gb=0;
    const bool va=readSlot(0,a,da,ga),vb=readSlot(1,b,db,gb);
    const bool ea=LittleFS.exists(paths[0]),eb=LittleFS.exists(paths[1]);
    if(!va&&!vb) {
        if(ea||eb){health_=StorageHealth::Corrupt;return false;}
        health_=StorageHealth::Ready;return save(data,now);
    }
    slot_=vb&&(!va||newerGeneration(gb,ga))?1:0;
    data=slot_?db:da;generation_=slot_?gb:ga;saved_=slot_?b:a;
    health_=((ea&&!va)||(eb&&!vb))?StorageHealth::Recovered:StorageHealth::Ready;
    return true;
}
bool PetStorage::save(const PetData& data,uint32_t now) {
    const uint8_t next=slot_^1;const auto record=encodeRecord(data,generation_+1);
    File f=LittleFS.open(paths[next],"w");
    if(!f){health_=StorageHealth::IoError;return false;}
    const bool written=f.write(record.data(),record.size())==record.size();f.flush();f.close();
    PetRecord verify{};PetData decoded{};uint32_t generation=0;
    if(!written||!readSlot(next,verify,decoded,generation)||verify!=record){health_=StorageHealth::IoError;return false;}
    slot_=next;generation_++;saved_=record;lastWrite_=now;health_=StorageHealth::Ready;return true;
}
void PetStorage::tick(const PetData& data,uint32_t now,bool touching) {
    if(touching)lastTouch_=now;
    if(!mounted_||health_==StorageHealth::Corrupt||health_==StorageHealth::IoError)return;
    // Batched checkpoints, maximum one write per 5 minutes, two seconds after release.
    if(elapsed(now,lastWrite_)<300000||elapsed(now,lastTouch_)<2000)return;
    if(encodeRecord(data,generation_)!=saved_)save(data,now);
}
bool PetStorage::provision(PetData& data,uint32_t now) {
    // Explicit user action only. Never format on a mount failure during boot.
    if(health_!=StorageHealth::Unformatted)return false;
    if(!LittleFS.format()){health_=StorageHealth::IoError;return false;}
    return begin(data,now);
}
}
