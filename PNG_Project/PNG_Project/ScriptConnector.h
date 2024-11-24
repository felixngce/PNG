#pragma once

#include <mono/metadata/assembly.h>
#include <mono/jit/jit.h>
#include <functional>

#include "Factory.h"

namespace png {
	class scriptConnectorType {
	public:
		static scriptConnectorType& getInstance() { static scriptConnectorType instance; return instance; }
		void init(factoryType& factoryRf);

		template<typename T>
		const T& getData(entityType entityID) {
			return componentFactory->getComponentData<T>(entityID);
		}

		template <typename T>
		void setData(entityType entityID, T&& data) {
			componentFactory->setComponent<T>(entityID, data);
		}

		bool hasMonoComponent(MonoType* monoType, entityType entityID);

		//temp
		std::size_t mapSize() { return entityHasMonoComponent.size(); }
	protected:
		template <typename T>
		bool hasComponent(entityType entityID) {
			componentIDType componentID = componentFactory->getComponentID<T>();
			signatureType entitySignature = componentFactory->getSignature(entityID);
			return entitySignature.test(static_cast<std::size_t>(componentID));
		}
	private:
		void addFunction();
		void addComponents();
	private:
		factoryType* componentFactory;
		std::unordered_map<MonoType*, std::function<bool(entityType)>> entityHasMonoComponent;
	private:
		scriptConnectorType() : componentFactory{}, entityHasMonoComponent{} {};
	};

	namespace scriptFunction {
		namespace internalCall {
			bool entityHasComponent(entityType entityID, MonoReflectionType* componentType);

			void positionComponenSetData(entityType entityID, positionComponentType* position);
			void positionComponentGetData(entityType entityID, positionComponentType* position);

			void xformComponentGetData(entityType entityID, xformComponentType* position);
			void xformComponentSetData(entityType entityID, xformComponentType* position);
		}
	}

}