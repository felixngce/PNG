#pragma once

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