#pragma once

#include "System.h"


namespace png {
	class transformationSystemType : public baseSystemType {
	public:
		transformationSystemType(factoryType& factoryRf, assetsManagerType& assetsManagerRf) : componentFactory{ factoryRf }, assetsManager{assetsManagerRf} {}

		void init() override;
		void update() override;
		void terminate() override;
		//static void transformationScalingInput(const InputEvents::Event& event);
	private:
		factoryType& componentFactory;
		assetsManagerType& assetsManager;

	};
}