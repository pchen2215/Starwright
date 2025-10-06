#include "move_procedure.h"

void proc::run_move_procedure(move_ctx context) {
    for (move_cmp& cmp: context.components) { cmp.position += cmp.velocity; }
}
