#pragma once
#include <array>
#include <cstddef>
#include "pet/PetState.h"
namespace pet {
constexpr size_t kRecordSize = 40;
using PetRecord = std::array<uint8_t,kRecordSize>;
PetRecord encodeRecord(const PetData& data, uint32_t generation);
bool decodeRecord(const PetRecord& record, PetData& data, uint32_t& generation);
constexpr bool newerGeneration(uint32_t a,uint32_t b) { return int32_t(a-b)>0; }
}
