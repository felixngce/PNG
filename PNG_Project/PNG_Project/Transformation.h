#pragma once

/*!*************************************************************************
\file   Transformation.h
\author Felix Ng Chin Ee, f.ng, 2301432
\par    f.ng@digipen.edu
\date   08/11/2024

\brief
This file declares the implementation for transformation.
it initialises, update and terminate.
contains xform, position, and color of object

the function consist of:
- init()
initialises and get the position, and kBoxCollider2D

- update()
updates transformation with scale, rotate, translate

- terminate()
unloads and terminate the onject.
**************************************************************************/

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