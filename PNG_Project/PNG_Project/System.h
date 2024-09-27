#pragma once

#include "Factory.h"

//This will the base class of all the system (like event system, entity system etc..)

namespace png {

	class engineSystemType {
	public:
		engineSystemType(factoryType factoryRf) : componentFactory{factoryRf}{}

		virtual void init() = 0;
		virtual void update() = 0;
		virtual void terminate() = 0;
	private:
		factoryType& componentFactory;

	};

	class systemManagerType {
	public:
		void init();
		void update();
		void terminate();
	private:
		//renderingSystemType renderingSystem;
		//
	};

}