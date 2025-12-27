#include "all_procedures.h"
#include "common/thread_pool/thread_pool.h"

/// <summary>
/// Runs the move procedure on a range of the data container.
/// </summary>
/// <param name="data">The data container.</param>
/// <param name="begin">The starting index of the range to process (inclusive).</param>
/// <param name="end">The ending index of the range to process (exclusive).</param>
static void process_range(ds::slot_map<sd::move>& data, size_t begin, size_t end) {

}

void ctxproc::move_procedure(ctx::MoveStorage& storage) {
    for (sd::move& move: storage._move_data) { move.apply(); }
}
