/* Start Header
*****************************************************************/
/*!
\file ScriptConnector.cpp
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par harriman.yuen@digipen.edu
\date Nov 21, 2024
\brief This contains implementation of the script Connector and the internal call function.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

#include "ScriptConnector.h"

#include <mono/jit/jit.h>

#include "Component.h"
#include "ScriptEngine.h"
#include "NewInputHandler.h"
#include "Engine.h"

#define ADD_INTERNAL_CALL(functionName) mono_add_internal_call("png.internalCall::" #functionName, scriptFunction::internalCall::functionName)
#define ADD_COMPONENT(componentName) componentFullName = "png."#componentName;\
									managedType = mono_reflection_type_from_name(componentFullName.data(), scriptEngineType::getInstance().getImage());\
									entityHasMonoComponent[managedType] = [](entityType entityID) {return scriptConnectorType::getInstance().hasComponent<componentName>(entityID);}\

namespace png {
	void png::scriptConnectorType::init(factoryType& factoryRf, assetsManagerType& assetsManagerRf, sceneManagerType& sceneManagerRf, audioSystemType& audioSystemRf) {
		componentFactory = &factoryRf;
		assetsManager = &assetsManagerRf;
		sceneManager = &sceneManagerRf;
		audioSystem = &audioSystemRf;
		addFunction();
		addComponents();
	}

	void scriptConnectorType::removeEntity(entityType entityID) {
		componentFactory->removeEntity(entityID);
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

	entityType scriptConnectorType::loadPrefab(std::string prefabName) {
		return componentFactory->loadPrefab(prefabName);
	}

	std::string scriptConnectorType::getCurrentScene() {
		return sceneManager->getCurrentScene();
	}

	void scriptConnectorType::transitionScene(std::string scene) {
		sceneManager->activateChangeScene(scene);
	}

	void scriptConnectorType::playBGM(std::string audioName){
		audioSystem->playAudio(audioName);
	}

	void scriptConnectorType::stopBGM(std::string audioName){
		audioSystem->pauseBGM(audioName);
	}

	void scriptConnectorType::unpauseBGM(std::string audioName) {
		audioSystem->unpauseBGM(audioName);
	}

	void scriptConnectorType::playSFX(std::string audioName){
		audioSystem->playAudio(audioName);
	}

	void scriptConnectorType::setBGMVol(std::string audioName, double volume){
		audioSystemType::adjustBGM(static_cast<float>(volume));
	}

	double scriptConnectorType::getBGMVol(){
		return static_cast<double>(audioSystem->getBGM());
	}

	void scriptConnectorType::setSFXVol(double volume){
		audioSystem->adjustSFX(static_cast<float>(volume));
	}

	double scriptConnectorType::getSFXVol(){
		return static_cast<double>(audioSystem->getSFX());
	}

	void scriptConnectorType::setMasterVol(double volume) {
		audioSystem->adjustMaster(static_cast<float>(volume));
	}

	double scriptConnectorType::getMasterVol() {
		return static_cast<double>(audioSystem->getMaster());
	}

	void scriptConnectorType::addFunction() {
		ADD_INTERNAL_CALL(positionComponentGetData);
		ADD_INTERNAL_CALL(positionComponenSetData);

		ADD_INTERNAL_CALL(xformComponentGetData);
		ADD_INTERNAL_CALL(xformComponentSetData);

		ADD_INTERNAL_CALL(colorComponentGetData);
		ADD_INTERNAL_CALL(colorComponentSetData);

		ADD_INTERNAL_CALL(textureComponentGetData);
		ADD_INTERNAL_CALL(textureComponentSetData);

		ADD_INTERNAL_CALL(textComponentGetData);
		ADD_INTERNAL_CALL(textComponentSetData);

		ADD_INTERNAL_CALL(deleteAnimatorComponent);
		ADD_INTERNAL_CALL(deleteSpriteSheetComponent);

		ADD_INTERNAL_CALL(animatorComponentGetData);
		ADD_INTERNAL_CALL(animatorComponentSetData);

		ADD_INTERNAL_CALL(spriteSheetComponentGetData);
		ADD_INTERNAL_CALL(spriteSheetComponentSetData);

		ADD_INTERNAL_CALL(entityHasComponent);
		ADD_INTERNAL_CALL(getReferencedEntity);
		ADD_INTERNAL_CALL(getReferencedEntitySize);
		ADD_INTERNAL_CALL(loadPrefab);
		ADD_INTERNAL_CALL(removeEntity);

		ADD_INTERNAL_CALL(getSceneMousePosition);
		ADD_INTERNAL_CALL(isMousePressed);
		ADD_INTERNAL_CALL(isMouseReleased);
		ADD_INTERNAL_CALL(mouseScroll);
		ADD_INTERNAL_CALL(resetMouseScroll);
		ADD_INTERNAL_CALL(isKeyDown);
		ADD_INTERNAL_CALL(isKeyReleased);
		ADD_INTERNAL_CALL(isKeyPressed);

		ADD_INTERNAL_CALL(getTextureSize);

		ADD_INTERNAL_CALL(getCurrentScene);
		ADD_INTERNAL_CALL(loadScene);
		ADD_INTERNAL_CALL(quitGame);

		ADD_INTERNAL_CALL(playBGM);
		ADD_INTERNAL_CALL(stopBGM);
		ADD_INTERNAL_CALL(unpauseBGM);
		ADD_INTERNAL_CALL(playSFX);
		ADD_INTERNAL_CALL(setBGMVol);
		ADD_INTERNAL_CALL(getBGMVol);
		ADD_INTERNAL_CALL(setSFXVol);
		ADD_INTERNAL_CALL(getSFXVol);
		ADD_INTERNAL_CALL(setMasterVol);
		ADD_INTERNAL_CALL(getMasterVol);

		ADD_INTERNAL_CALL(getCamPosition);
		ADD_INTERNAL_CALL(setCamPosition);

		ADD_INTERNAL_CALL(errorThrow);
	}

	void scriptConnectorType::addComponents() {
		std::string componentFullName{};
		MonoType* managedType{ nullptr };

		ADD_COMPONENT(positionComponentType);
		ADD_COMPONENT(xformComponentType);
		ADD_COMPONENT(colorComponentType);
		ADD_COMPONENT(textureComponentType);
		ADD_COMPONENT(textComponentType);
		ADD_COMPONENT(spriteSheetComponentType);
		ADD_COMPONENT(animatorComponentType);
		managedType;
	}

	namespace scriptFunction {
		namespace internalCall {
			//Entity
			bool entityHasComponent(entityType entityID, MonoReflectionType* componentType)
			{
				MonoType* monoComponentType = mono_reflection_type_get_type(componentType);
				return scriptConnectorType::getInstance().hasMonoComponent(monoComponentType, entityID);
			}
			entityType getReferencedEntity(entityType entityID, int index) {
				const std::vector<entityType>& array = scriptConnectorType::getInstance().getData<scriptComponentType>(entityID).referencedEntity;
				return array[index];
			}
			std::size_t getReferencedEntitySize(entityType entityID) {
				return scriptConnectorType::getInstance().getData<scriptComponentType>(entityID).referencedEntity.size();
			}
			entityType loadPrefab(MonoString* prefabName) {
				char* utf8String = mono_string_to_utf8(prefabName);
				std::string cppString(utf8String);
				return scriptConnectorType::getInstance().loadPrefab(cppString);
			}
			void removeEntity(entityType entityID) {
				scriptConnectorType::getInstance().removeEntity(entityID);
			}

			//Input
			#ifdef ENABLE_EDITOR
			void getSceneMousePosition(Vector2DType* outPosition) {
				double mouseX{}, mouseY{};
				InputHandler::getScenePosition(mouseX, mouseY);

				float fMouseX = static_cast<float>(mouseX);
				float fMouseY = static_cast<float>(mouseY);
				engineType::screenToWorldCoords(fMouseX, fMouseY, static_cast<float>(GLHelper::width), static_cast<float>(GLHelper::height));
				outPosition->x = fMouseX;
				outPosition->y = fMouseY;
			}
			#else
			void getSceneMousePosition(Vector2DType* outPosition) {
				double mouseX{}, mouseY{};
				InputHandler::getScenePosition(mouseX, mouseY);
				float fMouseX = static_cast<float>(mouseX);
				float fMouseY = static_cast<float>(mouseY);
				engineType::screenToWorldCoords(fMouseX, fMouseY, static_cast<float>(GLHelper::width), static_cast<float>(GLHelper::height));
				outPosition->x = fMouseX;
				outPosition->y = -fMouseY;

			}
			#endif // ENABLE_EDITOR


			bool isMousePressed(int button) {
				return InputEvents::MouseButtonEvent::isMouseButtonPressed(button);
			}
			bool isMouseReleased(int button) {
				return InputEvents::MouseButtonEvent::isMouseButtonReleased(button);
			}
			void mouseScroll(double* xOffset, double* yOffset) {
				*xOffset = static_cast<double>(InputHandler::mouseScrollOffset.x);
				*yOffset = static_cast<double>(InputHandler::mouseScrollOffset.y);
			}
			void resetMouseScroll() {
				InputHandler::mouseScrollOffset.x = 0;
				InputHandler::mouseScrollOffset.y = 0;
			}

			bool isKeyDown(int button) {
				return InputEvents::KeyEvent::isKeyRepeated(button);
			}
			bool isKeyReleased(int button) {
				return InputEvents::KeyEvent::isKeyReleased(button);
			}
			bool isKeyPressed(int button) {
				return InputEvents::KeyEvent::isKeyPressed(button);
			}

			//Assets
			void getTextureSize(entityType entityID, Vector2DType* texSize) {
				std::string texName = scriptConnectorType::getInstance().getData<textureComponentType>(entityID).textureName;
				textureType texData = scriptConnectorType::getInstance().getAssetData<textureType>(texName);
				texSize->x = static_cast<float>(texData.width);
				texSize->y = static_cast<float>(texData.height);
			}


			//Component


			void deleteAnimatorComponent(entityType entityID) {
				scriptConnectorType::getInstance().removeComponent<animatorComponentType>(entityID);
			}

			void deleteSpriteSheetComponent(entityType entityID)
			{
				scriptConnectorType::getInstance().removeComponent<spriteSheetComponentType>(entityID);
			}

			void animatorComponentGetData(entityType entityID, monoAnimatorComponentType* animator) {
				const animatorComponentType& data = scriptConnectorType::getInstance().getData<animatorComponentType>(entityID);
				MonoString* controllerMonoString = mono_string_new(mono_domain_get(), data.controller.c_str());
				animator->controller = controllerMonoString;
				animator->toPlay = data.toPlay;
			}
			void animatorComponentSetData(entityType entityID, monoAnimatorComponentType* animator) {
				std::string controllerStr = mono_string_to_utf8(animator->controller);
				animatorComponentType newAnimator{};
				newAnimator.controller = controllerStr;
				newAnimator.toPlay = animator->toPlay;
				scriptConnectorType::getInstance().setData<animatorComponentType>(entityID, std::move(newAnimator));
			}

			void spriteSheetComponentGetData(entityType entityID, monoSpriteSheetComponentType* spriteSheet) {
				const spriteSheetComponentType& data = scriptConnectorType::getInstance().getData<spriteSheetComponentType>(entityID);
 				MonoString* ssMonoString = mono_string_new(mono_domain_get(), data.spriteSheetName.c_str());
				spriteSheet->spriteSheetName = ssMonoString;
				std::cout << "SpriteSheetName: " << data.spriteSheetName << std::endl;
				spriteSheet->spriteSheetID = data.spriteSheetID;
				std::cout << "SpriteSheetID: " << data.spriteSheetID << std::endl;
				spriteSheet->hasEnded = data.hasEnded;
				std::cout << "Has ended: " << data.hasEnded << std::endl;
			}
			void spriteSheetComponentSetData(entityType entityID, monoSpriteSheetComponentType* spriteSheet){
				std::string controllerStr = mono_string_to_utf8(spriteSheet->spriteSheetName);
				spriteSheetComponentType newSpriteSheet{};
				newSpriteSheet.spriteSheetName = controllerStr;
				newSpriteSheet.spriteSheetID = spriteSheet->spriteSheetID;
				newSpriteSheet.hasEnded = spriteSheet->hasEnded;
				scriptConnectorType::getInstance().setData<spriteSheetComponentType>(entityID, std::move(newSpriteSheet));
			}

			void positionComponentGetData(entityType entityID, positionComponentType* position) {
				const positionComponentType& data = scriptConnectorType::getInstance().getData<positionComponentType>(entityID);

				position->pos.x = data.pos.x;
				position->pos.y = data.pos.y;
				position->layer = data.layer;
			}
			void positionComponenSetData(entityType entityID, positionComponentType* position) {
				positionComponentType posData = scriptConnectorType::getInstance().getData<positionComponentType>(entityID);
				positionComponentType newPosition = *position;
				scriptConnectorType::getInstance().setData<positionComponentType>(entityID, std::move(newPosition));
			}

			void xformComponentGetData(entityType entityID, xformComponentType* matrix) {
				const xformComponentType& data = scriptConnectorType::getInstance().getData<xformComponentType>(entityID);
				
				matrix->scale.x = data.scale.x;
				matrix->scale.y = data.scale.y;
				matrix->rotation = data.rotation;
			}
			void xformComponentSetData(entityType entityID, xformComponentType* matrix) {
				xformComponentType newPosition = *matrix;
				scriptConnectorType::getInstance().setData<xformComponentType>(entityID, std::move(newPosition));
			}

			void colorComponentGetData(entityType entityID, colorComponentType* color) {
				const colorComponentType& data = scriptConnectorType::getInstance().getData<colorComponentType>(entityID);
				
				color->r = data.r;
				color->g = data.g;
				color->b = data.b;
				color->a = data.a;
			}
			void colorComponentSetData(entityType entityID, colorComponentType* color) {
				colorComponentType newColor = *color;
				scriptConnectorType::getInstance().setData<colorComponentType>(entityID, std::move(newColor));
			}

			void velocityComponentGetData(entityType entityID, velocityComponentType* velocity) {
				const velocityComponentType& data = scriptConnectorType::getInstance().getData<velocityComponentType>(entityID);
				
				velocity->velocity.x = data.velocity.x;
				velocity->velocity.y = data.velocity.y;
			}
			void velocityComponentSetData(entityType entityID, velocityComponentType* velocity) {
				velocityComponentType newVelocity = *velocity;
				scriptConnectorType::getInstance().setData<velocityComponentType>(entityID, std::move(newVelocity));
			}

			void audioComponentGetData(entityType entityID, audioComponentType* audio) {
				const audioComponentType& data = scriptConnectorType::getInstance().getData<audioComponentType>(entityID);

				audio->audioName = data.audioName;
				audio->isPlaying = data.isPlaying;
				audio->type = data.type;
				audio->volume = data.volume;
			}
			void audioComponentSetData(entityType entityID, audioComponentType* audio) {
				audioComponentType newAudio = *audio;
				scriptConnectorType::getInstance().setData<audioComponentType>(entityID, std::move(newAudio));
			}

			void textureComponentGetData(entityType entityID, monoTextureComponentType* texture) {
				const textureComponentType& data = scriptConnectorType::getInstance().getData<textureComponentType>(entityID);

				texture->textureName = mono_string_new(scriptEngineType::getInstance().getAppDomain(), (data.textureName).c_str());
			}
			void textureComponentSetData(entityType entityID, monoTextureComponentType* texture) {
				textureComponentType newTexture{};
				newTexture.textureName = mono_string_to_utf8(texture->textureName);
				scriptConnectorType::getInstance().setData<textureComponentType>(entityID, std::move(newTexture));
			}

			void textComponentGetData(entityType entityID, monoTextComponentType* text) {
				const textComponentType& data = scriptConnectorType::getInstance().getData<textComponentType>(entityID);
				text->text = mono_string_new(scriptEngineType::getInstance().getAppDomain(), (data.text).c_str());
			}
			void textComponentSetData(entityType entityID, monoTextComponentType* text) {
				textComponentType newText{};
				newText.text = mono_string_to_utf8(text->text);
				scriptConnectorType::getInstance().setData<textComponentType>(entityID, std::move(newText));
			}
			//Scene
			MonoString* getCurrentScene() {
				return mono_string_new(scriptEngineType::getInstance().getAppDomain(), scriptConnectorType::getInstance().getCurrentScene().c_str());
			}
			void loadScene(MonoString* scene) {
				std::string sceneName{ mono_string_to_utf8(scene) };
				scriptConnectorType::getInstance().transitionScene(sceneName);
			}

			void quitGame(){
#ifdef ENABLE_EDITOR

#else
				currentContextType::getInstance().getWindowContext().quit();
#endif
			}

			//Audio
			void playBGM(MonoString* audioName) {
				scriptConnectorType::getInstance().playBGM(std::string{ mono_string_to_utf8(audioName) });
			}
			void stopBGM(MonoString* audioName){
				scriptConnectorType::getInstance().stopBGM(std::string{ mono_string_to_utf8(audioName) });
			}
			void unpauseBGM(MonoString* audioName) {
				scriptConnectorType::getInstance().unpauseBGM(std::string{ mono_string_to_utf8(audioName) });
			}
			void playSFX(MonoString* audioName){
				scriptConnectorType::getInstance().playSFX(std::string{ mono_string_to_utf8(audioName) });
			}
			void setBGMVol(MonoString* audioName, double volume){
				scriptConnectorType::getInstance().setBGMVol(std::string{ mono_string_to_utf8(audioName) }, volume);
			}
			double getBGMVol(){
				return scriptConnectorType::getInstance().getBGMVol();
			}
			void setSFXVol(double volume){
				scriptConnectorType::getInstance().setSFXVol(volume);
			}
			double getSFXVol(){
				return scriptConnectorType::getInstance().getSFXVol();
			}
			void setMasterVol(double volume) {
				scriptConnectorType::getInstance().setMasterVol(volume);
			}
			double getMasterVol() {
				return scriptConnectorType::getInstance().getMasterVol();
			}

			//Camera
			void getCamPosition(float* x, float* y) {
				glm::vec3 pos = engineType::camera.getPosition();
				*x = pos.x;
				*y = pos.y;
			}
			void setCamPosition(float x, float y) {
				engineType::camera.setPosition(x, y);
			}
			void errorThrow(MonoString* message){
				std::string convertedMsg{ mono_string_to_utf8(message) };
				throw convertedMsg;
			}
		}
	}


}