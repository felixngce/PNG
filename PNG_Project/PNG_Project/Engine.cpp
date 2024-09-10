#include "Engine.h"

namespace png {
	void engine::run() {
		physicSys.update();
	}

	void engine::quit() {
		running = false;
	}


	void engineSystem::update() {

	}
}
