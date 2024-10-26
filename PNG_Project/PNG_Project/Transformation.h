#pragma once

#include "System.h"

namespace png {
	class transformationSystemType : public baseSystemType {
	public:
		transformationSystemType(factoryType& factoryRf) : componentFactory{factoryRf}{}

		void init() override;
		void update() override;
		void terminate() override;
	private:
		factoryType& componentFactory;
	};
}