#include "Transformation.h"
#include "NewInputHandler.h"
#include "Engine.h"

namespace png {
    void transformationSystemType::init(){
        //Set the system signature
        setSignature(componentIDType::kPosition);
        setSignature(componentIDType::kXForm);
    }

    void transformationSystemType::update(){
		/*entityType selectedEntity = engineType::getSelectedEntity();
		double dt = FPSControlType::getInstance().getElapsedTime();
		//Scale selectedEntity larger
		if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_UP)) {
			//InputHandler::getInstance().key
			if (selectedEntity < componentFactory.getEntityCount()) {
				xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
				xformData.scale.x += 2.f * static_cast<float>(dt);
				xformData.scale.y += 2.f * static_cast<float>(dt);
				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
			}
		}
		//Scale selectedEntity smaller
		if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_DOWN)) {
			if (selectedEntity < componentFactory.getEntityCount()) {
				xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
				xformData.scale.x -= 2.f * static_cast<float>(dt);
				xformData.scale.y -= 2.f * static_cast<float>(dt);
				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
			}
		}

		//Rotate selectedEntity clockwise
		if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_LEFT)) {
			if (selectedEntity < componentFactory.getEntityCount()) {
				xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
				xformData.rotation += M_PI_2D * static_cast<float>(dt);
				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
			}
		}
		//Rotate selectedEntity counter-clockwise
		if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_RIGHT)) {
			if (selectedEntity < componentFactory.getEntityCount()) {
				xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
				xformData.rotation -= M_PI_2D * static_cast<float>(dt);
				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
			}
		}
		//Scale selectedEntity larger
		if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_W)) {
			//InputHandler::getInstance().key
			if (selectedEntity < componentFactory.getEntityCount()) {
				positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
				//posData.pos.x += 1.f * static_cast<float>(dt);
				posData.pos.y += 3.f * static_cast<float>(dt);
				componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
			}
		}
		//Scale selectedEntity larger
		if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_S)) {
			//InputHandler::getInstance().key
			if (selectedEntity < componentFactory.getEntityCount()) {
				positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
				//posData.pos.x += 1.f * static_cast<float>(dt);
				posData.pos.y -= 3.f * static_cast<float>(dt);
				componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
			}
		}
		//Scale selectedEntity larger
		if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_A)) {
			//InputHandler::getInstance().key
			if (selectedEntity < componentFactory.getEntityCount()) {
				positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
				posData.pos.x -= 3.f * static_cast<float>(dt);
				//posData.pos.y += 1.f * static_cast<float>(dt);
				componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
			}
		}
		//Scale selectedEntity larger
		if (InputHandler::getInstance().isKeyPressed(GLFW_KEY_D)) {
			//InputHandler::getInstance().key
			if (selectedEntity < componentFactory.getEntityCount()) {
				positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
				posData.pos.x += 3.f * static_cast<float>(dt);
				//posData.pos.y += 1.f * static_cast<float>(dt);
				componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
			}
		}
		*/
    }

    void transformationSystemType::terminate(){

    }
}
