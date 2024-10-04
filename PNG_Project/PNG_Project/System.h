#pragma once
/*!*************************************************************************
\file   System.h
\author Felix Ng Chin Ee, f.ng, 2301432
\par    f.ng@digipen.edu
\date   03/10/2024

\brief
This file defines the engineSystemType and systemManagerType classes, which serve as the base framework for different systems
within the engine, such as rendering, event, or entity systems.

The classes included are:
- engineSystemType: A base class for all engine systems. It provides basic system management with virtual functions for initialization,
  updating, and termination. It holds references to the component factory and the assets manager to manage resources efficiently.

- systemManagerType: A manager class that handles different systems by storing them in a container, initializing, updating, and
  terminating each system as required.

The file also contains the systemIDType enumeration to uniquely identify each system (e.g., rendering system).

**************************************************************************/

#include "Factory.h"
#include "Entity.h"
//This will the base class of all the system (like event system, entity system etc..)

namespace png {
	class assetsManagerType;
	
	enum class systemIDType : std::size_t {
		renderingSysID = 0
	};
	class engineSystemType {
	public:
		engineSystemType(factoryType& factoryRf, assetsManagerType& assetsManagerRf) : componentFactory{ factoryRf }, assetsManager{assetsManagerRf} {}
		virtual ~engineSystemType() = default;  // Ensure the destructor is virtual

		virtual void init() = 0;
		virtual void update() = 0;
		virtual void terminate() = 0;

		void setSignature(componentIDType);
		const signatureType& getSignature();
	protected:
		factoryType& componentFactory;
		assetsManagerType& assetsManager;
	private:
		signatureType systemSignature;
	};

	class systemManagerType {
	public:
		const signatureType& getSignature(systemIDType);

		void init(factoryType &factoryRf, assetsManagerType& assetsManagerRf);
		void update();
		void terminate();
	

	private:
		std::vector<std::unique_ptr<engineSystemType>> systemArray;  // Container to hold different systems
	};

}