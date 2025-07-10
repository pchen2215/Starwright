#include "async.h"
#include "pool.h"

static async::Pool POOL;

void async::initialize() { POOL.initialize(); }
void async::terminate() { POOL.terminate(); }
void async::queue_job(const std::function<void()>& job) { POOL.queue_job(job); }
void async::wait() { POOL.wait(); }
size_t async::worker_count() { return std::thread::hardware_concurrency() * 2 / 3; }
