#include "all_procedures.h"
#include "common/thread_pool/thread_pool.h"

void ctxproc::move_procedure(MoveContext& context) {
    ds::slot_map<move_cmp>& components = context._components;

    // Determine job size
    size_t num_jobs = thread_pool::worker_count() * 8;
    size_t job_size = components.capacity() / num_jobs;

    /*

    // Assign jobs to worker threads
    size_t begin = 0;
    size_t end = 0;
    if (job_size > 0) for (size_t i = 0; i < num_jobs - 1; i++) {
        begin = end;
        end = (i + 1) * job_size;
        auto job = [j = begin, k = end, &components]() mutable {
            for (; j < k; j++) if (components.valid(j)) { components[j].apply(); }
        };
        pool::queue_job(job);
    }

    // Process final job on main thread
    for (; end < components.capacity(); end++) if (components.valid(end)) {
        components[end].apply();
    }
    pool::wait();

    */
}
