#include "PetRecord.h"
namespace pet {
namespace {
void put(PetRecord& r,size_t offset,uint64_t n,size_t count) { for(size_t i=0;i<count;++i)r[offset+i]=uint8_t(n>>(8*i)); }
uint64_t get(const PetRecord& r,size_t offset,size_t count) { uint64_t n=0;for(size_t i=0;i<count;++i)n|=uint64_t(r[offset+i])<<(8*i);return n; }
uint32_t crc(const PetRecord& r) {
    uint32_t c=0xffffffff;
    for(size_t i=0;i<36;++i) {c^=r[i];for(int b=0;b<8;++b)c=(c>>1)^((c&1)?0xedb88320u:0u);}
    return ~c;
}
}
PetRecord encodeRecord(const PetData& d,uint32_t generation) {
    PetRecord r{};r[0]='G';r[1]='A';r[2]='T';r[3]='O';r[4]=1;r[6]=kRecordSize;
    put(r,8,generation,4);r[12]=d.happiness;r[13]=d.energy;r[14]=d.affection;r[15]=d.brightness;r[16]=d.autonomous?1:0;
    put(r,20,d.livedSeconds,8);put(r,28,d.lastInteractionSeconds,8);put(r,36,crc(r),4);return r;
}
bool decodeRecord(const PetRecord& r,PetData& d,uint32_t& generation) {
    if(r[0]!='G'||r[1]!='A'||r[2]!='T'||r[3]!='O'||r[4]!=1||r[5]!=0||r[6]!=kRecordSize||r[7]!=0||get(r,36,4)!=crc(r))return false;
    if(r[12]>100||r[13]>100||r[14]>100||r[15]<1||r[15]>16||r[16]>1||get(r,28,8)>get(r,20,8))return false;
    d.happiness=r[12];d.energy=r[13];d.affection=r[14];d.brightness=r[15];d.autonomous=r[16]!=0;
    d.livedSeconds=get(r,20,8);d.lastInteractionSeconds=get(r,28,8);generation=uint32_t(get(r,8,4));return true;
}
}
