#include "system.h"

void System::advance() {
	for (GalaxyObject* obj: members_) {
		obj->advance();
	}
}