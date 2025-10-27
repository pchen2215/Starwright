#include "all_procedures.h"
#include "common/thread_pool/thread_pool.h"

/// <summary>
/// Runs the move procedure on a range of a component list.
/// </summary>
/// <param name="components">The components.</param>
/// <param name="begin">The starting index of the range to process (inclusive).</param>
/// <param name="end">The ending index of the range to process (exclusive).</param>
static void process_range(ds::slot_map<cmp::move>& components,
                          size_t begin, size_t end) {

}

void ctxproc::move_procedure(MoveContext& context) {
    ds::slot_map<cmp::move>& components = context._components;
    for (cmp::move& cmp: components) { cmp.apply(); }
}
