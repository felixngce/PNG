#pragma once

/* Start Header
*****************************************************************/
/*!
\file	Logic.h
\author		Harriman Yuen, 2301447, harriman.yuen
			Yu XiaoTing, 2301512, xiaoting.yu
			Sherrayne Chloe Tay, 2301525, tay.h
			Gabriel Peh, 2301454, peh.j
			Felix Ng Chin Ee, 2301432, f.ng
			Soo En Serene, 2301500, s.enserene
\par		harriman.yuen@digipen.edu, xiaoting.yu@digipen.edu,
			tay.h@digipen.edu,
			peh.j@digipen.edu, f.ng@digipen.edu, s.enserene@digipen.edu
\date		Nov 30, 2024
\
\brief	This file declares logic system to update object
		with the script

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#include "System.h"
#include "Factory.h"
#include "ScriptConnector.h"
#include "Assets.h"

/*
	Logic system to update object with the script
*/
namespace png {
	class baseEventType;

	class logicSystemType : public baseSystemType {
	public:
		logicSystemType(factoryType& factoryRf, assetsManagerType& assetsManagerRf, sceneManagerType& sceneManagerRf, audioSystemType& audioSystemRf) : componentFactory{ factoryRf }, assetsManager{ assetsManagerRf },
			sceneManager{ sceneManagerRf }, audioSystem{ audioSystemRf } {}

		/**************************************************************************/
		/*!
			\brief
			Initializes the logic system.

			\details
			- Sets the system's signature to require `kPosition` and `kScript` components.
			- Initializes the script connector with the component factory.
			- Instantiates script classes for all active entities that match the signature.
			- Ensures that the script's name matches the corresponding C# class name for proper instantiation.
		 */
		 /**************************************************************************/
		void init() override;

		/**************************************************************************/
		/*!
			\brief
			Updates the logic system every frame.

			\details
			- Retrieves the elapsed time (`dt`) from the FPS control.
			- If hot script reloading is enabled, it re-instantiates script classes for all matching entities.
			- Calls the `OnUpdate` function for each script instance tied to entities that match the signature.
		 */
		 /**************************************************************************/
		void update() override;

		/**************************************************************************/
		/*!
			\brief
			Terminates the logic system.

			\details
			Placeholder function for any cleanup operations when the system is terminated.
		 */
		 /**************************************************************************/
		void terminate() override;

		/**************************************************************************/
		/*!
			\brief
			Processes an incoming event.

			\details
			Placeholder function for handling specific events that affect the logic system.
			Currently unimplemented.
		 */
		 /**************************************************************************/
		void processEvent(baseEventType event);

	private:
		factoryType& componentFactory;
		assetsManagerType& assetsManager;
		sceneManagerType& sceneManager;
		audioSystemType& audioSystem;
	};

}
