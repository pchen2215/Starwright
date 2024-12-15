#include "market.h"
#include "order.h"
#include <stdlib.h>
#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <cmath>

int main() {
	Market market;
	const char* clr = "cls";
	
	#if __APPLE__
		clr = "clear";
	#elif __linux__
		clr = "clear";
	#endif

	while (true) {
		system(clr);
		market.print_market_state(0);
		std::string st;
		std::string price, quantity;
		std::cout << "(b) bid\n(a) ask\n";
		std::cin >> st >> price >> quantity;
		if (st == "b") market.bid(0, stoi(price), stoi(quantity));
		else if (st == "a") market.ask(0, stoi(price), stoi(quantity));
		else exit(1);
	}
}