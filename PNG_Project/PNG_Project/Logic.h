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

		void init() override;
		void update() override;
		void terminate() override;

		void processEvent(baseEventType event);

	private:
		factoryType& componentFactory;
	};


}
