/*!*************************************************************************
\file   Transformation.cpp
\author Felix Ng Chin Ee, f.ng, 2301432
\par    f.ng@digipen.edu
\date   08/11/2024

\brief
This file defines the implementation for transformation.
it initialises, update and terminate.
contains xform, position, and color of object

the function consist of:
- init()
initialises and get the position, and kBoxCollider2D

- update()
updates transformation with scale, rotate, translate

- terminate()
unloads and terminate the onject.
**************************************************************************/

#include "Transformation.h"
#include "NewInputHandler.h"
#include "Engine.h"
#include "Assets.h"

namespace png {
    void transformationSystemType::init(){
        //Set the system signature
        setSignature(componentIDType::kPosition);
        setSignature(componentIDType::kXForm);
		setSignature(componentIDType::kBoxCollider2D);
    }
	void printGLMMatrix3(const glm::mat4& matrix) {
		std::cout << std::fixed << std::setprecision(4);  // Set precision for floating point
		for (int i = 0; i < 4; ++i) {
			std::cout << "| ";
			for (int j = 0; j < 4; ++j) {
				std::cout << matrix[i][j] << " ";
			}
			std::cout << "|" << std::endl;
		}
	}
    void transformationSystemType::update(){

		//const static float width = 100.f;
		//const static float height = 100.f;
		
		size_t maxEntity = componentFactory.getMaxEntity();
		for (std::size_t i{}; i < maxEntity; ++i) {
			if (i == maxEntity - 1) {
				std::cout << "Check" << std::endl;
			}
			if ((getSignature() & componentFactory.getSignature(i)) == getSignature()) {
				if (i == 7) {
					positionComponentType posData = componentFactory.getComponentData<positionComponentType>(i);
				}
				xformMatrixComponentType xformMatrixData{};

				Matrix4x4::Mtx44Identity(xformMatrixData.xformMatrix);
				setSignature(componentIDType::kXForm);

				xformComponentType xformData = componentFactory.getComponentData<xformComponentType>(i);
				setSignature(componentIDType::kPosition);

				positionComponentType posData = componentFactory.getComponentData<positionComponentType>(i);
				setSignature(componentIDType::kColor);

				colorComponentType colorData = componentFactory.getComponentData<colorComponentType>(i);
				setSignature(componentIDType::kTexture);
				textureComponentType texData = componentFactory.getComponentData<textureComponentType>(i);
				//if (componentFactory.getSignature(i) & static_cast<std::bitset<32>>(componentFactory.getComponentID<textureComponentType>())) {

				//}
				//textureComponentType texData = componentFactory.getComponentData<textureComponentType>(i);
				//assetsManager.
				/*float posX = posData.pos.x / (GLHelper::width / 2);
				float posY = posData.pos.y / (GLHelper::height / 2);*/

				float posX = posData.pos.x;
				float posY = posData.pos.y;

				//float scaleX = xformData.scale.x * (width / GLHelper::width);  // Scale relative to the width
				//float scaleY = xformData.scale.y * (height / GLHelper::height); // Scale relative to the height

				float scaleX{}, scaleY{};
				if (texData.textureName == "" && componentFactory.hasComponent<textComponentType>(i)) {
					textComponentType textData = componentFactory.getComponentData<textComponentType>(i);
					std::string textStr = textData.text;
					const auto& characters = FontRenderer::CharMapList[0];
					float totalWidth = 0.f;
					char prevChar = ' ';
					for (char c : textStr) {
						FT_Vector kerning = { 0, 0 };
						if (characters.find(c) != characters.end()) {
							//if (prevChar != ' ' && (FontRenderer::faceList[0]->face_flags & FT_FACE_FLAG_KERNING)) {
							//	FT_UInt prevGlyphIndex = FT_Get_Char_Index(FontRenderer::faceList[0],prevChar);
							//	FT_UInt glyphIndex = FT_Get_Char_Index(FontRenderer::faceList[0], c);
							//	FT_Get_Kerning(FontRenderer::faceList[0], prevGlyphIndex, glyphIndex, FT_KERNING_DEFAULT, &kerning);
							//}
							float kerningOffset = static_cast<float>(kerning.x >> 6);
							const Character& ch = characters.at(c);

							float advanceInPixels = static_cast<float>(ch.Advance >> 6) + kerningOffset;

							totalWidth += advanceInPixels;
						}
						else {
							// If missing character, you might skip or add a placeholder width
							// totalWidth += [some fallback, maybe space width]

							totalWidth += 0.5f;
						}
						prevChar = c;
					}
					scaleX = totalWidth * xformData.scale.x;
					scaleY = static_cast<float>(FontRenderer::GetLineHeight()) * xformData.scale.y;

					//continue;
					/*scaleX = 10000.f;
					scaleY = 1.f;*/
				}
				else {
					textureType texAssetData = assetsManager.getAsset<textureType>(texData.textureName);

					scaleX = texAssetData.width * xformData.scale.x;
					scaleY = texAssetData.height * xformData.scale.y;
				}

				//float scaleX = xformData.scale.x, scaleY = xformData.scale.y;

				Matrix4x4 scaleMatrix, rotMatrix, transMatrix;
				Matrix4x4::Mtx44Scale(scaleMatrix, scaleX, scaleY,1);
				Matrix4x4::Mtx44RotRad(rotMatrix, xformData.rotation);
				Matrix4x4::Mtx44Translate(transMatrix, posX, posY,0);

				//xformMatrixData.xformMatrix = scaleMatrix * rotMatrix * transMatrix;
				xformMatrixData.xformMatrix = transMatrix * rotMatrix * scaleMatrix;
				// M V P
				// Camera x (xformMatrixData)
				boxCollider2DComponentType boxColliderData = componentFactory.getComponentData<boxCollider2DComponentType>(i);
				boxColliderData.height = scaleY;
				boxColliderData.width = scaleX;
				componentFactory.setComponent<boxCollider2DComponentType>(i, boxColliderData);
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


