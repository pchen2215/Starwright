#include "all_procedures.h"

void ctxproc::move_procedure(ctx::MoveStorage& storage, ez::thread_pool* tp) {
    ds::slot_map<sd::move>& data = storage._move_data;
    if (tp == nullptr) {
        for (sd::move& move: data) { move.apply(); }
    } else {

        /* TODO: use ezlib parallelization */

    }
}
