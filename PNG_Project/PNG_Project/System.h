#pragma once

#include "Factory.h"
#include "Entity.h"
//This will the base class of all the system (like event system, entity system etc..)

namespace png {
	enum class systemIDType : std::size_t {
		renderingSysID = 0
	};
	class engineSystemType {
	public:
		engineSystemType(factoryType &factoryRf) : componentFactory{factoryRf}{}
		virtual ~engineSystemType() = default;  // Ensure the destructor is virtual

		virtual void init() = 0;
		virtual void update() = 0;
		virtual void terminate() = 0;

		void setSignature(componentIDType);
		const signatureType& getSignature();
	protected:
		factoryType& componentFactory;
	private:
		signatureType systemSignature;
	};

	class systemManagerType {
	public:
		static systemManagerType& getInstance() { static systemManagerType systemManager; return systemManager; }

		const signatureType& getSignature(systemIDType);
		
		void init(factoryType &factoryRf);
		void update();
		void terminate();
	

	private:
		std::vector<std::unique_ptr<engineSystemType>> systemArray;  // Container to hold different systems
	};

}