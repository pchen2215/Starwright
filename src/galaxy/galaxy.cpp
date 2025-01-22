#include "galaxy.h"
#include <thread>

std::vector<GalaxyObject*> Galaxy::galaxy_objects_ = std::vector<GalaxyObject*>();
std::vector<GalaxyObject*> Galaxy::top_level_objects_ = std::vector<GalaxyObject*>();
GalaxyObject Galaxy::origin_ = GalaxyObject();

GalaxyObject& Galaxy::origin() { return origin_; }
const GalaxyObject& Galaxy::origin() const { return origin_; }
bool Galaxy::has_object(const GalaxyObject& gal_obj) const { 
	if (gal_obj.id_ >= num_objects()) return false;
	return galaxy_objects_[gal_obj.id_] == &gal_obj;
}
size_t Galaxy::num_objects() const { return galaxy_objects_.size(); }

void Galaxy::advance(const Time& interval) {
	size_t work_per_thread[ORBITAL_CALC_THREADS + 1];
	size_t work_allocated = 0;
	work_per_thread[0] = 0;
	// distribute GalaxyObjects across threads
	work_per_thread[ORBITAL_CALC_THREADS] = top_level_objects_.size();
	for (int i = 1; i < ORBITAL_CALC_THREADS; i++) {
		work_allocated += top_level_objects_.size() / ORBITAL_CALC_THREADS;
		work_per_thread[i] = work_allocated;
	}
	// multithreaded orbit calculations
	std::thread* threads[ORBITAL_CALC_THREADS - 1];
	for (int i = 0; i < ORBITAL_CALC_THREADS - 1; i++) {
		threads[i] = new std::thread(&Galaxy::threaded_advance, this, 
			work_per_thread[i], work_per_thread[i + 1], interval);
	}
	threaded_advance(work_per_thread[ORBITAL_CALC_THREADS - 1], top_level_objects_.size(), interval);
	for (int i = 0; i < ORBITAL_CALC_THREADS - 1; i++) {
		threads[i]->join();
		delete threads[i];
	}
}

void Galaxy::add_object(GalaxyObject& new_gal_obj) {
	new_gal_obj.id_ = galaxy_objects_.size();
	galaxy_objects_.push_back(&new_gal_obj);
	if (new_gal_obj.anchor_ == &origin_) {
		top_level_objects_.push_back(&new_gal_obj);
	}
}
void Galaxy::remove_object(const GalaxyObject& gal_obj) {
	assert(galaxy_objects_[gal_obj.id_] == &gal_obj);
	galaxy_objects_[gal_obj.id_] = galaxy_objects_.back();
	galaxy_objects_[gal_obj.id_]->id_ = gal_obj.id_;
	galaxy_objects_.pop_back();
	if (gal_obj.anchor_ == &origin_) {
		for (size_t i = 0; i < top_level_objects_.size(); i++) {
			if (top_level_objects_[i] == &gal_obj) {
				top_level_objects_[i] = top_level_objects_.back();
				top_level_objects_.pop_back();
			}
		}
	}
}
void Galaxy::clear() { for (GalaxyObject* gal_obj : galaxy_objects_) delete gal_obj; }

void Galaxy::threaded_advance(size_t begin, size_t end, const Time& interval) {
	for (; begin < end; begin++) top_level_objects_[begin]->advance(interval);
}