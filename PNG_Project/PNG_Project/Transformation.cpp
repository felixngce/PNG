#include "Transformation.h"
#include "NewInputHandler.h"
#include "Engine.h"
#include "Assets.h"
namespace png {
    void transformationSystemType::init(){
        //Set the system signature
        setSignature(componentIDType::kPosition);
        setSignature(componentIDType::kXForm);
    }

    void transformationSystemType::update(){

		int entityCount = 0;
		const static float width = 1000.f;
		const static float height = 1000.f;
		size_t maxEntity = componentFactory.getMaxEntity();
		for (std::size_t i{}; i < maxEntity; ++i) {
			if ((getSignature() & componentFactory.getSignature(i)) == getSignature()) {

				

				xformMatrixComponentType xformMatrixData{};

				Matrix3x3::Mtx33Identity(xformMatrixData.xformMatrix);

				xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(i);
				positionComponentType posData = componentFactory.getComponentData<positionComponentType>(i);
				colorComponentType colorData = componentFactory.getComponentData<colorComponentType>(i);

				float posX = posData.pos.x / GLHelper::width;
				float posY = posData.pos.y / GLHelper::height;
				float scaleX = width * xformData.scale.x / GLHelper::width;
				float scaleY = height * xformData.scale.y / GLHelper::height;
				Matrix3x3 scaleMatrix, rotMatrix, transMatrix;
				Matrix3x3::Mtx33Scale(scaleMatrix, scaleX, scaleY);
				Matrix3x3::Mtx33RotRad(rotMatrix, xformData.rotation);
				Matrix3x3::Mtx33Translate(transMatrix, posX, posY);

				xformMatrixData.xformMatrix = scaleMatrix * rotMatrix * transMatrix;


				componentFactory.setComponent<xformMatrixComponentType>(i, xformMatrixData);

			}
		}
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
	/*
	void transformationSystemType::transformationScalingInput(const InputEvents::Event& event) {
		const auto& keyEvent = static_cast<const InputEvents::KeyEvent&>(event);
		png::entityType selectedEntity = png::engineType::getSelectedEntity();
		double dt = png::FPSControlType::getInstance().getElapsedTime();

		if (selectedEntity < componentFactory.getEntityCount()) {
			// Check for key presses using a switch statement
			switch (keyEvent.key) {
				// Scale selected entity larger
			case GLFW_KEY_UP: {
				png::xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
				xformData.scale.x += 2.f * static_cast<float>(dt);
				xformData.scale.y += 2.f * static_cast<float>(dt);
				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
				break;
			}
							// Scale selected entity smaller
			case GLFW_KEY_DOWN: {
				png::xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
				xformData.scale.x -= 2.f * static_cast<float>(dt);
				xformData.scale.y -= 2.f * static_cast<float>(dt);
				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
				break;
			}
							  // Rotate selected entity clockwise
			case GLFW_KEY_LEFT: {
				png::xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
				xformData.rotation += M_PI_2D * static_cast<float>(dt);
				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
				break;
			}
							  // Rotate selected entity counter-clockwise
			case GLFW_KEY_RIGHT: {
				png::xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(selectedEntity);
				xformData.rotation -= M_PI_2D * static_cast<float>(dt);
				componentFactory.setComponent<xformComponentType>(selectedEntity, xformData);
				break;
			}
							   // Move selected entity up
			case GLFW_KEY_W: {
				png::positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
				posData.pos.y += 3.f * static_cast<float>(dt);
				componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
				break;
			}
						   // Move selected entity down
			case GLFW_KEY_S: {
				png::positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
				posData.pos.y -= 3.f * static_cast<float>(dt);
				componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
				break;
			}
						   // Move selected entity left
			case GLFW_KEY_A: {
				png::positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
				posData.pos.x -= 3.f * static_cast<float>(dt);
				componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
				break;
			}
						   // Move selected entity right
			case GLFW_KEY_D: {
				png::positionComponentType posData = componentFactory.getComponentData<positionComponentType>(selectedEntity);
				posData.pos.x += 3.f * static_cast<float>(dt);
				componentFactory.setComponent<positionComponentType>(selectedEntity, posData);
				break;
			}
			default:
				break;
			}
		}
		*/
}


