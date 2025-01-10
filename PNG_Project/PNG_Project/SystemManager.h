#pragma once

/* Start Header
*****************************************************************/
/*!
\file	SystemManager.h
\author	Harriman Yuen, 2301447, harriman.yuen
		Yu XiaoTing, 2301512, xiaoting.yu
		Sherrayne Chloe Tay, 2301525, tay.h
		Gabriel Peh, 2301454, peh.j
		Felix Ng Chin Ee, 2301432, f.ng
		Soo En Serene, 2301500, s.enserene
\par	harriman.yuen@digipen.edu, xiaoting.yu@digipen.edu, tay.h@digipen.edu,
		peh.j@digipen.edu, f.ng@digipen.edu, s.enserene@digipen.edu
\date	30/11/2024
\
\brief This contains declarations and implementations of classes and
functions as well as the calling of other functions for system manager.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

// file headers
#include "rendering.h"
#include "Transformation.h"
#include "Factory.h"
#include "Assets.h"
#include "Logic.h"
#include "InputLogic.h"
#include "Audio.h"
#include "Animation.h"

namespace png {

	class systemManagerType {
	public:
		/**************************************************************************/
		/*!
			\brief
			Constructor for `systemManagerType`, initializes all systems based on
			the editor or runtime mode.

			\param factoryRf
			Reference to the factory responsible for creating game objects.

			\param assetsManagerRf
			Reference to the assets manager handling game resources.
		 */
		 /**************************************************************************/
		systemManagerType(factoryType& factoryRf, assetsManagerType& assetsManagerRf, sceneManagerType& sceneManagerRf);

		/**************************************************************************/
		/*!
			\brief
			Retrieves the signature of a specified system.

			\param systemID
			The ID of the system whose signature is required.

			\return
			The signature associated with the given system ID.
		 */
		 /**************************************************************************/
		const signatureType getSignature(systemIDType);

		/**************************************************************************/
		/*!
			\brief
			Initializes all systems managed by the `systemManagerType` instance.
		 */
		 /**************************************************************************/
		void init();

		/**************************************************************************/
		/*!
			\brief
			Updates all systems managed by the `systemManagerType` instance, while
			measuring and outputting their execution time per frame.
		 */
		 /**************************************************************************/
		void update();

		/**************************************************************************/
		/*!
			\brief
			Terminates all systems managed by the `systemManagerType` instance.
		 */
		 /**************************************************************************/
		void terminate();

		/**************************************************************************/
		/*!
			\brief
			A unique pointer to the rendering system responsible for rendering graphics.
			The specific type of rendering system depends on whether the editor
			or runtime mode is active.
		 */
		 /**************************************************************************/
		std::unique_ptr<renderingSystemType> renderingSystem;

		//TEMPORARY
		void playAudio(std::string audioName) {
			audioSystem.playAudio(audioName);
		}

		void pauseAllChannels() {
			audioSystem.pauseAllChannels();
		}
		void unpauseAllChannels() {
			audioSystem.unpauseAllChannels();
		}

	private:
		
		/**************************************************************************/
		/*!
			\brief
			A unique pointer to the input logic system responsible for handling
			input and logic specific to the current mode (editor or runtime).
		 */
		 /**************************************************************************/
		std::unique_ptr<inputLogicSystemType> inputLogicSystem;

		/**************************************************************************/
		/*!
			\brief
			The transformation system responsible for updating and managing
			the transformation components (e.g., position, rotation, scale)
			of entities in the system.
		 */
		 /**************************************************************************/
		transformationSystemType transformationSystem;

		/**************************************************************************/
		/*!
			\brief
			The logic system responsible for executing game logic,
			such as behaviors, AI, and event handling.
		 */
		 /**************************************************************************/
		logicSystemType logicSystem;

		/**************************************************************************/
		/*!
			\brief
			The audio system responsible for managing and updating audio playback
			and sound effects within the application.
		 */
		 /**************************************************************************/
		audioSystemType audioSystem;
		animationSystemType animationSystem;
	};
}
