#include "system_generator.h"
#include "../mapobjects/system.h"

System* SystemGenerator::generate() const {
    return new System;
}
