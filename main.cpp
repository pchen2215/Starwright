#include "market.h"
#include "order.h"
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
	Agent user, spawner;
	user.set_name("SPAWNER 1");
	spawner.set_name("SPAWNER 2");
	Inventory user_inventory, spawner_inventory;
	user.add_inventory(&user_inventory);
	spawner.add_inventory(&spawner_inventory);
	user.print_assets();
	spawner.print_assets();

	std::cout << "GIVING ITEM 1 x5000 TO SPAWNER 2...\n";
	Asset* new_asset = new Asset(1);
	new_asset->set_owner(&spawner);
	new_asset->set_quantity(5000);
	spawner_inventory.add_item(new_asset);
	user.print_assets();
	spawner.print_assets();

	std::cout << "SPAWNER 2 CREATING SELL ORDER FOR ITEM 1 x5000 @ $0.05...\n";
	market.ask(&spawner_inventory, 1, 5, 5000);
	market.print_market_state(1);

	std::cout << "GIVING ITEM 1 x5000 TO SPAWNER 1...\n";
	new_asset = new Asset(1);
	new_asset->set_owner(&user);
	new_asset->set_quantity(5000);
	user_inventory.add_item(new_asset);
	user.print_assets();
	spawner.print_assets();

	std::cout << "SPAWNER 1 CREATING BUY ORDER FOR ITEM 1 x7000 @ $0.05...\n";
	market.bid(&user_inventory, 1, 5, 7000);
	user.print_assets();
	spawner.print_assets();
	market.print_market_state(1);

	std::cout << "GIVING ITEM 2 x5000 TO SPAWNER 1...\n";
	new_asset = new Asset(2);
	new_asset->set_owner(&user);
	new_asset->set_quantity(5000);
	user_inventory.add_item(new_asset);
	user.print_assets();
	spawner.print_assets();

	std::cout << "SPAWNER 1 CREATING SELL ORDER FOR ITEM 1 x4000 @ $0.05...\n";
	market.ask(&user_inventory, 1, 5, 4000);
	user.print_assets();
	spawner.print_assets();
	market.print_market_state(1);
	std::cout << "TAKING ITEM 1 4000 FROM SPAWNER 1...\n";
	new_asset = user_inventory.remove_item(1, 4000);
	user.print_assets();
	spawner.print_assets();

	return 0;
}