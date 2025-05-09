#ifndef __COMPONENT_H__
#define __COMPONENT_H__

#include "component_list.h"
#include "types/include.h"
#include <bitset>

constexpr uint8_t COMPONENT_LIMIT = UINT8_MAX;
using ComponentID = uint8_t;
using Signature = std::bitset<COMPONENT_LIMIT>;

#endif
