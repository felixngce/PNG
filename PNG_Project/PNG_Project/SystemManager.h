/* Start Header
*****************************************************************/
/*!
\file SystemManager.h
\author Yuen Harriman, Harriman.yuen@digipen.edu, 2301447 (100%)
\par Harriman.yuen@digipen.edu
\date Nov 30, 2024
\brief This contains declaration of the systemManager and its related function

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

#pragma once
#include "rendering.h"
#include "Transformation.h"
#include "Factory.h"
#include "Assets.h"
#include "Logic.h"
#include "InputLogic.h"
#include "Audio.h"

namespace png {

	/*
		SystemManager manages all the system that going to operate on the respective component data of the entity
	*/
	class systemManagerType {
	public:
		/*
		\brief
			Constructor with param. It takes in factory and asssets manager reference to pass to different systems to operate
		\param factoryRf
			reference of the component factory
		\param assetsManagerRf
			reference of the assets manager
		*/
		systemManagerType(factoryType& factoryRf, assetsManagerType& assetsManagerRf);
		
		/*
		\brief
			To get the system singature of respective system
		\param systemID
			Id of the system
		\return
			the system signature
		*/
		const signatureType& getSignature(systemIDType systemID);

		/*
		\brief
			Initialization of all the systems
		*/
		void init();
		/*
		\brief
			call update function of all systems
		*/
		void update();
		/*
		\brief
			Termination of all the systems
		*/
		void terminate();


	private:
		//renderingSystemType renderingSystem;
		std::unique_ptr<renderingSystemType> renderingSystem;
		std::unique_ptr<inputLogicSystemType> inputLogicSystem;
		//Make a base class, 
		// 
		//std::unique_ptr<LogicSystemType> editorLogicSystem;
		transformationSystemType transformationSystem;
		logicSystemType logicSystem;
		audioSystemType audioSystem;
	};
}