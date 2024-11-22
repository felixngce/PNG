#include "ScriptConnector.h"

#include <mono/jit/jit.h>

#include "Component.h"
#include "ScriptEngine.h"

#define ADD_INTERNAL_CALL(functionName) mono_add_internal_call("png.internalCall::" #functionName, scriptFunction::internalCall::functionName)
#define ADD_COMPONENT(componentName) componentFullName = "png."#componentName;\
									managedType = mono_reflection_type_from_name(componentFullName.data(), scriptEngineType::getInstance().getImage());\
									entityHasMonoComponent[managedType] = [](entityType entityID) {return scriptConnectorType::getInstance().hasComponent<componentName>(entityID);}\

namespace png {
	//factoryType* scriptConnectorType::componentFactory = nullptr;
	//std::unordered_map<MonoType*, std::function<bool(entityType)>> scriptConnectorType::entityHasMonoComponent{};

	void png::scriptConnectorType::init(factoryType& factoryRf) {
		componentFactory = &factoryRf;
		addFunction();
		addComponents();
	}

	bool scriptConnectorType::hasMonoComponent(MonoType* monoType, entityType entityID)
	{
		if (entityHasMonoComponent.find(monoType) == entityHasMonoComponent.end()) {
			throw("No mono Type found in this entity");
		}
		else {
			return entityHasMonoComponent[monoType](entityID);
		}
	}

	void scriptConnectorType::addFunction() {
		ADD_INTERNAL_CALL(positionComponentGetData);
		ADD_INTERNAL_CALL(positionComponenSetData);

		ADD_INTERNAL_CALL(xformComponentGetData);
		ADD_INTERNAL_CALL(xformComponentSetData);

		ADD_INTERNAL_CALL(entityHasComponent);
	}

	void scriptConnectorType::addComponents() {
		std::string componentFullName{};
		MonoType* managedType{ nullptr };

		ADD_COMPONENT(positionComponentType);
		ADD_COMPONENT(xformComponentType);
		managedType;
	}

	namespace scriptFunction {
		namespace internalCall {
			bool entityHasComponent(entityType entityID, MonoReflectionType* componentType)
			{
				MonoType* monoComponentType = mono_reflection_type_get_type(componentType);
				return scriptConnectorType::getInstance().hasMonoComponent(monoComponentType, entityID);
			}

			void positionComponentGetData(entityType entityID, positionComponentType* position) {
				position->pos.x = scriptConnectorType::getInstance().getData<positionComponentType>(entityID).pos.x;
				position->pos.y = scriptConnectorType::getInstance().getData<positionComponentType>(entityID).pos.y;
			}

			void positionComponenSetData(entityType entityID, positionComponentType* position) {
				positionComponentType newPosition = *position;
				scriptConnectorType::getInstance().setData<positionComponentType>(entityID, std::move(newPosition));
			}

			void xformComponentGetData(entityType entityID, xformComponentType* matrix) {
				matrix->scale.x = scriptConnectorType::getInstance().getData<xformComponentType>(entityID).scale.x;
				matrix->scale.y = scriptConnectorType::getInstance().getData<xformComponentType>(entityID).scale.y;
				matrix->rotation = scriptConnectorType::getInstance().getData<xformComponentType>(entityID).rotation;
			}

			void xformComponentSetData(entityType entityID, xformComponentType* matrix) {
				xformComponentType newPosition = *matrix;
				scriptConnectorType::getInstance().setData<xformComponentType>(entityID, std::move(newPosition));
			}
		}
	}


}