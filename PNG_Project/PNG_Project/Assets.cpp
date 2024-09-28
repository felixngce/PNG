#include "Assets.h"

namespace png {
	void assetsBaseType::setID(assetsIDType newID) {
		assetsID = newID;
		return;
	}

	const assetsIDType& assetsBaseType::getID() {
		return assetsID;
	}
}