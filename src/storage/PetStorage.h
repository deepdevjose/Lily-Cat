#pragma once
#include "PetRecord.h"
#include "ui/Screens.h"
namespace pet {
class PetStorage {
public:
    bool begin(PetData& data,uint32_t now);
    void tick(const PetData& data,uint32_t now,bool touching);
    bool provision(PetData& data,uint32_t now);
    StorageHealth health() const { return health_; }
private:
    bool save(const PetData& data,uint32_t now);
    StorageHealth health_ = StorageHealth::Unformatted;
    bool mounted_ = false;
    uint8_t slot_ = 1;
    uint32_t generation_ = 0,lastWrite_ = 0,lastTouch_ = 0;
    PetRecord saved_{};
};
}
