#include "market.h"
#include "agent.h"
#include "inventory.h"
#include "asset.h"
#include <stdlib.h>
#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <cmath>

int main() {
	Market market;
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

	std::cout << "GIVING ITEM 1 x5000 TO SPAWNER 2...\n";
	spawner2_inventory.direct_add("item1", 5000);
	spawner1.print_assets();
	spawner2.print_assets();
	std::cout << "\n";

	std::cout << "SPAWNER 2 CREATING SELL ORDER FOR ITEM 1 x5000 @ $0.05...\n";
	new_order = market.ask(spawner2, "item1", 5, 5000, spawner2_inventory);
	if (new_order != nullptr) spawner2.add_order(*new_order);
	market.print_market_state("item1");
	spawner1.print_assets();
	spawner2.print_assets();
	spawner2.print_orders();
	std::cout << "\n";

	std::cout << "GIVING ITEM 1 x5000 TO SPAWNER 1...\n";
	spawner1_inventory.direct_add("item1", 5000);
	spawner1.print_assets();
	spawner2.print_assets();
	std::cout << "\n";

	std::cout << "SPAWNER 1 CREATING BUY ORDER FOR ITEM 1 x7000 @ $0.05...\n";
	new_order = market.bid(spawner1, "item1", 5, 7000, spawner1_inventory);
	if (new_order != nullptr) spawner1.add_order(*new_order);
	market.print_market_state("item1");
	spawner1.print_assets();
	spawner1.print_orders();
	spawner2.print_assets();
	std::cout << "\n";

	std::cout << "GIVING ITEM 2 x5000 TO SPAWNER 1...\n";
	spawner1_inventory.direct_add("item2", 5000);
	spawner1.print_assets();
	spawner2.print_assets();
	std::cout << "\n";

	std::cout << "SPAWNER 1 CREATING SELL ORDER FOR ITEM 1 x4000 @ $0.05...\n";
	new_order = market.ask(spawner1, "item1", 5, 4000, spawner1_inventory);
	if (new_order != nullptr) spawner1.add_order(*new_order);
	market.print_market_state("item1");
	spawner1.print_assets();
	spawner1.print_orders();
	spawner2.print_assets();
	std::cout << "\n";

	std::cout << "TAKING ITEM 1 4000 FROM SPAWNER 1...\n";
	spawner1_inventory.remove("item1", 4000);
	spawner1.print_assets();
	spawner2.print_assets();

	return 0;
}