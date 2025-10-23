#include "all_procedures.h"
#include "common/thread_pool/thread_pool.h"

/// <summary>
/// Runs the move procedure on a range of a component list.
/// </summary>
/// <param name="components">The components.</param>
/// <param name="begin">The starting index of the range to process (inclusive).</param>
/// <param name="end">The ending index of the range to process (exclusive).</param>
static void process_range(ds::slot_map<move_cmp>& components,
                          size_t begin, size_t end) {

}

void ctxproc::move_procedure(MoveContext& context) {
    ds::slot_map<move_cmp>& components = context._components;
    for (move_cmp& cmp: components) { cmp.apply(); }
}
