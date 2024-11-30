#pragma once
#include "System.h"
#include "Factory.h"
#include "NewInputHandler.h"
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
	};

	//class editorInputLogicSystemType : public inputLogicSystemType {
	//public:
	//	editorInputLogicSystemType(factoryType& factoryRf) : inputLogicSystemType{ factoryRf } {}
	//	void init() override;
	//	void update() override;
	//	void terminate() override;
	//};

}