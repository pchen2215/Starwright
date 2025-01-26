#include "economy/agent.h"
#include "economy/asset/asset.h"
#include "economy/asset/asset_data.h"
#include "economy/inventory.h"
#include "economy/market.h"
#include "galaxy/galaxy.h"
#include "galaxy/galaxy_object.h"
#include "utils/location.h"
#include "utils/namelist.h"
#include "utils/vec2.h"

#include <stdlib.h>
#include <fstream>

int main() {
	bool economy_testing = true;
	bool galaxy_testing = true;

	if (economy_testing) {
		AssetData test_data1;
		AssetData test_data2;
		Asset test_asset("Grain", "Maize, wheat, beans, rice, and other cereal or legume grasses grown for human consumption.", 1);
		test_asset.add_tag("food");
		test_data1.add_asset(test_asset);

		assert(test_data1.num_assets() == test_data2.num_assets());
		assert(test_data1[0].name() == "Grain");
		assert(test_data2[0].name() == "Grain");
		assert(test_data1.assets_with_tag("food").size() == 1);
		assert(test_data1.assets_with_tag("food").contains(0));

		AssetData().debug_print();

		Location location;
		Market market(location);
		Agent spawner1, spawner2;
		spawner1.set_name("SPAWNER 1");
		spawner2.set_name("SPAWNER 2");
		Inventory spawner1_inventory, spawner2_inventory;
		spawner1_inventory.set_max_capacity(100000);
		spawner2_inventory.set_max_capacity(200000);
		spawner1.add_inventory(spawner1_inventory);
		spawner2.add_inventory(spawner2_inventory);
		Market::Order* new_order = nullptr;

		spawner1.print_assets();
		spawner2.print_assets();
		std::cout << "\n";

		std::cout << "GIVING GRAIN x5000 TO SPAWNER 2...\n";
		spawner2_inventory.direct_add(1, 5000);
		spawner1.print_assets();
		spawner2.print_assets();
		std::cout << "\n";

		std::cout << "SPAWNER 2 CREATING SELL ORDER FOR GRAIN x5000 @ $0.05...\n";
		new_order = market.ask(spawner2, 1, 5, 5000, spawner2_inventory);
		if (new_order != nullptr) spawner2.add_order(*new_order);
		market.print_market_state(1);
		spawner1.print_assets();
		spawner2.print_assets();
		spawner2.print_orders();
		std::cout << "\n";

		std::cout << "GIVING GRAIN x5000 TO SPAWNER 1...\n";
		spawner1_inventory.direct_add(1, 5000);
		spawner1.print_assets();
		spawner2.print_assets();
		std::cout << "\n";

		std::cout << "SPAWNER 1 CREATING BUY ORDER FOR GRAIN x7000 @ $0.05...\n";
		new_order = market.bid(spawner1, 1, 5, 7000, spawner1_inventory);
		if (new_order != nullptr) spawner1.add_order(*new_order);
		market.print_market_state(1);
		spawner1.print_assets();
		spawner1.print_orders();
		spawner2.print_assets();
		std::cout << "\n";

		std::cout << "GIVING GRAIN x5000 TO SPAWNER 1...\n";
		spawner1_inventory.direct_add(1, 5000);
		spawner1.print_assets();
		spawner2.print_assets();
		std::cout << "\n";

		std::cout << "SPAWNER 1 CREATING SELL ORDER FOR GRAIN x4000 @ $0.05...\n";
		new_order = market.ask(spawner1, 1, 5, 4000, spawner1_inventory);
		if (new_order != nullptr) spawner1.add_order(*new_order);
		market.print_market_state(1);
		spawner1.print_assets();
		spawner1.print_orders();
		spawner2.print_assets();
		std::cout << "\n";

		std::cout << "TAKING GRAIN x4000 FROM SPAWNER 1...\n";
		spawner1_inventory.remove(1, 4000);
		spawner1.print_assets();
		spawner2.print_assets();
	} 

	if (galaxy_testing) {
		std::cout << "TESTING: STANDARD NAMELIST\n";
		std::ifstream input("namelist.txt");
		Namelist test_namelist(input);
		std::unordered_map<std::string, int> name_freq;
		for (int i = 0; i < 100000; i++) {
			name_freq[test_namelist.generate()]++;
		}
		for (std::pair<std::string, int> elem: name_freq) {
			std::cout << "name " << elem.first << " appeared " << elem.second / 1000.0 << "% of times\n";
		}
		name_freq.clear();
		std::cout << "TESTING: UNIQUE NAMELIST\n";
		std::ifstream input2("namelist.txt");
		UniqueNamelist test_namelist2(input2);
		for (int i = 0; i < 100000; i++) {
			std::string name = test_namelist2.generate();
			name_freq[name]++;
			test_namelist2.enable_name(name);
		}
		for (std::pair<std::string, int> elem : name_freq) {
			std::cout << "name " << elem.first << " appeared " << elem.second / 1000.0 << "% of times\n";
		}

		Galaxy test_galaxy;
		GalaxyObject test_sat;
		test_sat.set_anchor(&test_galaxy.origin());
		test_galaxy.add_top_obj(&test_sat);
		test_sat.orbit().set_distance(100000.0);
		test_sat.orbit().set_orbital_speed(0.0001);
		GalaxyObject test_sat2;
		test_sat2.set_anchor(&test_sat);
		test_sat2.orbit().set_distance(1000.0);
		test_sat2.orbit().set_orbital_speed(0.01);
		GalaxyObject test_sat3;
		test_sat3.set_anchor(&test_sat2);
		test_sat3.orbit().set_distance(100.0);
		test_sat3.orbit().set_orbital_speed(0.1);
		std::ofstream ostr("orbitdata.txt");
		for (int i = 0; i < 1440 / MINUTES_PER_ORBIT_ADVANCE; i++) {
			test_galaxy.advance();
			assert(fabs(test_galaxy.origin().position().distance_to(test_sat.position()) - 100000.0) < 1.0);
			assert(fabs(test_sat.position().distance_to(test_sat2.position()) - 1000.0) < 1.0);
			assert(fabs(test_sat2.position().distance_to(test_sat3.position()) - 100.0) < 1.0);
			ostr << test_sat.position().to_string() << "\n";
			ostr << test_sat2.position().to_string() << "\n";
			ostr << test_sat3.position().to_string() << "\n";
		}

		int num_stars = 3000;
		int planets_per_star = 5;
		int planetoids_per_star = 50;
		int ships_per_star = 200;

		for (int i = 0; i < num_stars; i++) {
			GalaxyObject* stress_test_star = new GalaxyObject();
			stress_test_star->set_anchor(&test_galaxy.origin());
			test_galaxy.add_top_obj(stress_test_star);
			stress_test_star->orbit().set_distance(1000000.0);
			stress_test_star->orbit().set_orbital_speed(0.0000000001);
			for (int j = 0; j < planets_per_star; j++) {
				GalaxyObject* stress_test_planet = new GalaxyObject();
				stress_test_planet->set_anchor(stress_test_star);
				stress_test_planet->orbit().set_distance(10000.0);
				stress_test_planet->orbit().set_orbital_speed(0.0001);
				GalaxyObject* stress_test_moon = new GalaxyObject();
				stress_test_moon->set_anchor(stress_test_planet);
				stress_test_moon->orbit().set_distance(1000.0);
				stress_test_moon->orbit().set_orbital_speed(0.01);
			}
			for (int j = 0; j < planetoids_per_star - planets_per_star; j++) {
				GalaxyObject* stress_test_planetoid = new GalaxyObject();
				stress_test_planetoid->set_anchor(stress_test_star);
				stress_test_planetoid->orbit().set_distance(10000.0);
				stress_test_planetoid->orbit().set_orbital_speed(0.0001);
			}
			if (i < 200) for (int k = 0; k < ships_per_star; k++) {
				GalaxyObject* stress_test_ship = new GalaxyObject();
				stress_test_ship->set_anchor(stress_test_star);
				stress_test_ship->orbit().set_distance(1000.0);
				stress_test_ship->orbit().set_orbital_speed(0.001);
			}
		}
		assert(test_galaxy.num_objects() == num_stars + num_stars * (planets_per_star + planetoids_per_star) + (200 * ships_per_star) + 4);

		for (int i = 0; i < 1440 / MINUTES_PER_ORBIT_ADVANCE; i++) {
			test_galaxy.advance();
		}
	}


	return 0;
}
