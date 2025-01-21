#include "galaxy.h"
#include <thread>

std::vector<GalaxyObject*> Galaxy::galaxy_objects_ = std::vector<GalaxyObject*>();
GalaxyObject Galaxy::origin_ = GalaxyObject();

GalaxyObject& Galaxy::origin() { return origin_; }
const GalaxyObject& Galaxy::origin() const { return origin_; }
bool Galaxy::has_object(const GalaxyObject& gal_obj) const { 
	if (gal_obj.id_ >= num_objects()) return false;
	return galaxy_objects_[gal_obj.id_] == &gal_obj;
}
size_t Galaxy::num_objects() const { return galaxy_objects_.size(); }

void Galaxy::advance(const Time& interval) {
	// thread configuration
	int num_threads = std::thread::hardware_concurrency() - 2;
	if (num_objects() < num_threads) num_threads = 1;
	// distribute GalaxyObjects across threads
	size_t* work_per_thread = new size_t[num_threads + 1];
	size_t work_allocated = 0;
	work_per_thread[0] = 0;
	work_per_thread[num_threads] = num_objects();
	for (int i = 1; i < num_threads; i++) {
		work_allocated += num_objects() / num_threads;
		work_per_thread[i] = work_allocated;
	}
	// multithreaded orbit calculations
	std::thread** threads = new std::thread*[num_threads];
	for (int i = 0; i < num_threads; i++) {
		threads[i] = new std::thread(&Galaxy::threaded_advance, this, 
			work_per_thread[i], work_per_thread[i + 1], interval);
	}
	for (int i = 0; i < num_threads; i++) {
		threads[i]->join();
		delete threads[i];
	}
	// release memory
	delete[] work_per_thread;
	delete[] threads;
	origin_.update_position();
}

void Galaxy::add_object(GalaxyObject& new_gal_obj) {
	new_gal_obj.id_ = galaxy_objects_.size();
	galaxy_objects_.push_back(&new_gal_obj);
}
void Galaxy::remove_object(const GalaxyObject& gal_obj) {
	assert(galaxy_objects_[gal_obj.id_] == &gal_obj);
	galaxy_objects_[gal_obj.id_] = galaxy_objects_.back();
	galaxy_objects_[gal_obj.id_]->id_ = gal_obj.id_;
	galaxy_objects_.pop_back();
}
void Galaxy::clear() { for (GalaxyObject* gal_obj : galaxy_objects_) delete gal_obj; }

void Galaxy::threaded_advance(size_t begin, size_t end, const Time& interval) {
	for (; begin < end; begin++) galaxy_objects_[begin]->advance_orbit(interval);
}
