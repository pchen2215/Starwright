#include "time_module.h"

Timestamp& TimeModule::now() { return _now; }
const Timestamp& TimeModule::now() const { return _now; }
