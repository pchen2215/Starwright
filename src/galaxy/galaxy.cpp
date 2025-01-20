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
	// distribute GalaxyObjects across threads
	int num_threads = std::thread::hardware_concurrency() - 2;
	if (num_objects() < num_threads) num_threads = num_objects();
	size_t* objects_per_thread = new size_t[num_threads + 1];
	size_t objects_allocated = 0;
	objects_per_thread[0] = 0;
	objects_per_thread[num_threads] = num_objects();
	for (int i = 1; i < num_threads; i++) {
		objects_allocated += num_objects() / num_threads;
		objects_per_thread[i] = objects_allocated;
	}
	// multithreaded orbit calculations
	std::vector<std::thread> threads;
	bool* thread_signals = new bool[num_threads];
	for (int i = 0; i < num_threads; i++) {
		thread_signals[i] = true;
	}
	for (int i = 0; i < num_threads; i++) {
		threads.emplace_back(std::thread(&Galaxy::threaded_advance, this,
			objects_per_thread[i], objects_per_thread[i + 1], interval));
	}
	delete[] objects_per_thread;
	for (int i = 0; i < num_threads; i++) {
		threads[i].join();
	}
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
