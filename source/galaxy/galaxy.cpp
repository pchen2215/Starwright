#include "galaxy.h"
#include <thread>

std::vector<GalaxyObject*> Galaxy::galaxy_objects_ = std::vector<GalaxyObject*>();
System Galaxy::galaxy_ = System();
GalaxyObject Galaxy::origin_ = GalaxyObject();

void Galaxy::create() {
	int num_star_systems = 3000;
	int planets_per_system = 5;
	int planetoids_per_system = 50;
	int moons_per_planet = 3;
	for (int i = 0; i < num_star_systems; i++) {
		GalaxyObject* new_star = new GalaxyObject();
		new_star->set_anchor(&origin_);
		new_star->orbit().set_distance(10000000.0);
		new_star->orbit().set_orbital_speed(0.0000001);
		for (int j = 0; j < planets_per_system + planetoids_per_system; j++) {
			GalaxyObject* new_planet = new GalaxyObject();
			new_planet->set_anchor(new_star);
			new_planet->orbit().set_distance(100000.0);
			new_planet->orbit().set_orbital_speed(0.00001);
			if (j < planets_per_system) for (int k = 0; k < moons_per_planet; k++) {
				GalaxyObject* new_moon = new GalaxyObject();
				new_moon->set_anchor(new_planet);
				new_moon->orbit().set_distance(1000.0);
				new_moon->orbit().set_orbital_speed(0.001);
			}
		}
	}
}
void Galaxy::clear() {
	for (GalaxyObject* gal_obj: galaxy_objects_) {
		delete gal_obj;
	}
	galaxy_objects_.clear();
}

GalaxyObject& Galaxy::origin() { return origin_; }
const GalaxyObject& Galaxy::origin() const { return origin_; }
bool Galaxy::has_object(const GalaxyObject& gal_obj) const { 
	if (gal_obj.id_ >= num_objects()) {
		return false;
	} else return galaxy_objects_[gal_obj.id_] == &gal_obj;
}
size_t Galaxy::num_objects() const { return galaxy_objects_.size(); }

void Galaxy::advance() {
	size_t work_per_thread[ORBITAL_CALC_THREADS + 1] = { };
	size_t work_allocated = 0;
	// distribute GalaxyObjects across threads
	work_per_thread[ORBITAL_CALC_THREADS] = origin_.num_satellites();
	for (int i = 1; i < ORBITAL_CALC_THREADS; i++) {
		work_allocated += origin_.num_satellites() / ORBITAL_CALC_THREADS;
		work_per_thread[i] = work_allocated;
	}
	// multithreaded orbit calculations
	std::thread* threads[ORBITAL_CALC_THREADS - 1] = { };
	for (int i = 0; i < ORBITAL_CALC_THREADS - 1; i++) {
		threads[i] = new std::thread(&Galaxy::threaded_advance, this, 
			work_per_thread[i], work_per_thread[i + 1]);
	}
	threaded_advance(work_per_thread[ORBITAL_CALC_THREADS - 1], origin_.num_satellites());
	for (int i = 0; i < ORBITAL_CALC_THREADS - 1; i++) {
		threads[i]->join();
		delete threads[i];
	}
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

void Galaxy::threaded_advance(size_t begin, size_t end) {
	for (; begin < end; begin++) origin_.satellites_[begin]->advance();
}