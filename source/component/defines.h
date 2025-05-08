#ifndef COMPONENT_DEFINES_H
#define COMPONENT_DEFINES_H

#include <bitset>

constexpr uint8_t COMPONENT_LIMIT = UINT8_MAX;
using ComponentID = uint8_t;
using ComponentSignature = std::bitset<COMPONENT_LIMIT>;

#endif
