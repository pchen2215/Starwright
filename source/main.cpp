#include "economy/agent.h"
#include "economy/asset/asset.h"
#include "economy/asset/asset_data.h"
#include "economy/inventory.h"
#include "economy/market.h"
#include "galaxy/galaxy.h"
#include "utils/location.h"
#include "utils/namelist.h"
#include "utils/vec2.h"

#include <stdlib.h>
#include <fstream>

int main() {
    bool economy_testing = false;
    bool galaxy_testing = true;
    bool name_gen_testing = false;

    if (economy_testing) {
        std::cout << "LOADING ASSETDATA.TXT...\n";
        std::ifstream file("../../../resources/assetdata.txt");
        AssetData().load(file);
        AssetData().debug_print();

        Location location;
        Market market(location);
        Agent spawner1("SPAWNER 1");
        Agent spawner2("SPAWNER 2");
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
        std::cout << "MINOR GALAXY ORBITAL TEST\n";
        System* test_star = new System(false);
        System* test_planet = new System(true);
        test_star->add_member(test_planet);
        test_planet->orbit()->set_radius(100000.0);
        test_planet->orbit()->set_speed(0.001);
        System* test_moon = new System(true);
        test_planet->add_member(test_moon);
        test_moon->orbit()->set_radius(2000.0);
        test_moon->orbit()->set_speed(0.1);
        std::ofstream ostr("../../../resources/orbitdata.txt");
        ostr << test_star->position().x << ", " << test_star->position().y << "\n";
        for (int i = 0; i < 400; i++) {
            ostr << test_planet->position().x << ", " << test_planet->position().y << "\n";
            ostr << test_moon->position().x << ", " << test_moon->position().y << "\n";
            test_planet->advance();
        }
        ostr.close();

        std::cout << "TESTING: GALAXY GENERATION\n";
        Galaxy test_galaxy;
        test_galaxy.create();
        std::cout << "made " << test_galaxy.num_star_systems() << " star systems, " << test_galaxy.num_systems() << " total systems, and " << test_galaxy.num_system_objects() << " system objects.\n";
        std::cout << "STRESS TESTING: GALAXY ORBITS\n";
        for (int i = 0; i < 1440 / MINUTES_PER_ORBIT_ADVANCE; i++) {
            test_galaxy.advance();
        }
    }

    if (name_gen_testing) {
        std::cout << "TESTING: STANDARD NAMELIST\n";
        std::ifstream input("../../../resources/namelists/namelist.txt");
        Namelist test_namelist(input);
        std::unordered_map<std::string, int> name_freq;
        for (int i = 0; i < 1000000; i++) {
            name_freq[test_namelist.generate()]++;
        }
        for (std::pair<std::string, int> elem : name_freq) {
            std::cout << "name " << elem.first << " appeared " << elem.second / 10000.0 << "% of times\n";
        }
        name_freq.clear();
        std::cout << "TESTING: UNIQUE NAMELIST\n";
        std::ifstream input2("../../../resources/namelists/namelist.txt");
        UniqueNamelist test_namelist2(input2);
        for (int i = 0; i < 1000000; i++) {
            std::string name = test_namelist2.generate();
            name_freq[name]++;
            test_namelist2.enable(name);
        }
        for (std::pair<std::string, int> elem : name_freq) {
            std::cout << "name " << elem.first << " appeared " << elem.second / 10000.0 << "% of times\n";
        }
    }
    return 0;
}
