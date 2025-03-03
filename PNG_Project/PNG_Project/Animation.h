#pragma once
/*!************************************************************************
\file   Animation.h
\author Felix Ng Chin Ee, 2301432, f.ng
\para	f.ng@digipen.edu
\date   30/11/2024

\brief
This file defines the functions needed for animation.
**************************************************************************/

#include "System.h"
#include "Factory.h"
#include "NewInputHandler.h"
#include "Assets.h"
namespace png {

	class animationSystemType : public baseSystemType {
	public:
		animationSystemType(factoryType& factoryRf, assetsManagerType& assetsManagerRf) : componentFactory{ factoryRf }, assetsManager{ assetsManagerRf } {}

		virtual void init() override;
		virtual void update() override; 
		virtual void terminate() override;

		//void processEvent(baseEventType event);

	protected:
		factoryType& componentFactory;
		assetsManagerType& assetsManager;
		std::unordered_map<entityType, std::unique_ptr<controllerType>> controllerMap;

	};

	class editorAnimationSystemType : public animationSystemType {
	public:
		editorAnimationSystemType(factoryType& factoryRf, assetsManagerType& assetsManagerRf) : animationSystemType{ factoryRf, assetsManagerRf }{}
		void init() override;
		void update() override;
		void terminate() override;
	};

}