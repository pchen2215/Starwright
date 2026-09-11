#include "sizes.h"
#include "engine/ui/metrics.h"

void ui::init_metrics() {
    ui::metrics.insert(CONTEXT_MENU, { 240, 0 });
    ui::metrics.insert(PLANET_MENU, { 500, 500 }); // TEMP - actual size tbd
}
