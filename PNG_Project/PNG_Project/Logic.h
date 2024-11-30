/* Start Header
*****************************************************************/
/*!
\file Logic.h
\author Yuen Harriman, Harriman.yuen@digipen.edu, 2301447 (100%)
\par Harriman.yuen@digipen.edu
\date Nov 29, 2024
\brief This contains declaration of Logic System and its related funcgtion

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

#pragma once
#include "System.h"
#include "Factory.h"
#include "ScriptConnector.h"

/*
	Logic system to update object with the script
*/
namespace png {
	class baseEventType;

	class logicSystemType : public baseSystemType {
	public:
		logicSystemType(factoryType& factoryRf) : componentFactory{ factoryRf } {}

		/*
		\brief
			1. Initialize the signature of the system that decide of the component type to operate
			2. Initialize the script connector that uses factory to access entity data
			3. Check for active logic script component and check whether its valid in c# script and instantiate the script if valid
		*/
		void init() override;

		/*
		\brief
			1. To operate on the script
			2. Check for reload and reload the script instance if needed
		*/
		void update() override;
		void terminate() override;

		void processEvent(baseEventType event);

	private:
		factoryType& componentFactory;
	};


}
