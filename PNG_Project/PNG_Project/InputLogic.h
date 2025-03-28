#pragma once

/* Start Header
*****************************************************************/
/*!
\file	InputLogic.h
\author Felix Ng Chin Ee, 2301432, f.ng
		Tay Hui Shi Sherrayne Chloe, 2301535, tay.h
\para	f.ng@digipen.edu
		tay.h@digipen.edu
\date   30/11/2024
\
\brief This contains declarations for the input logic of the 
engine. It includes the init, update, terminate function, as
well as other functions for input logic.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

// file headers
#include "System.h"
#include "Factory.h"
#include "NewInputHandler.h"

namespace png {
	extern bool altTabOrCtrlAltDeletePressed;

	class inputLogicSystemType : public baseSystemType {
	public:
		inputLogicSystemType(factoryType& factoryRf) : componentFactory{ factoryRf } {}

		/**************************************************************************/
		/*!
			\brief
			Initializes the `inputLogicSystemType`. Currently, this function does
			not perform any specific actions.
		 */
		 /**************************************************************************/
		virtual void init() override;

		/**************************************************************************/
		/*!
			\brief
			Updates the `inputLogicSystemType`. Currently, this function does not
			perform any specific actions.
		 */
		 /**************************************************************************/
		virtual void update() override;

		/**************************************************************************/
		/*!
			\brief
			Terminates the `inputLogicSystemType`. Currently, this function does not
			perform any specific actions.
		 */
		 /**************************************************************************/
		virtual void terminate() override;
		//void windowFocusCallback(GLFWwindow* window, int focused);
		void altTabKeyCheck(const InputEvents::Event& event);
		void spaceKeyCheck(const InputEvents::Event& event);
		void escKeyCheck(const InputEvents::Event& event);
		static bool isFocused(GLFWwindow* window);
		void isMinimiseScreen(GLFWwindow* window);
		

		//void processEvent(baseEventType event);

	protected:

		/**************************************************************************/
		/*!
			\brief
			Adds an offset to the position of a specified entity.

			\param entityID
			The ID of the entity whose position will be modified.

			\param x
			The offset to be added along the x-axis.

			\param y
			The offset to be added along the y-axis.
		 */
		 /**************************************************************************/
		void addOntoEntityPos(entityType entityID, float x, float y);
		factoryType& componentFactory;
	};

	class editorInputLogicSystemType : public inputLogicSystemType {
	public:
		
		editorInputLogicSystemType(factoryType& factoryRf) : inputLogicSystemType{ factoryRf } {}
		
		/**************************************************************************/
		/*!
			\brief
			Initializes the `editorInputLogicSystemType`, setting its signature
			to include the position component.
		 */
		/**************************************************************************/
		void init() override;

		/**************************************************************************/
		/*!
			\brief
			Updates the `editorInputLogicSystemType`. Handles dragging of selected
			entities by calculating the mouse movement offset and applying it to the
			entity's position.
		*/
		/**************************************************************************/
		void update() override;

		/**************************************************************************/
		/*!
			\brief
			Terminates the `editorInputLogicSystemType`. Currently, this function does
			not perform any specific actions.
		*/
		/**************************************************************************/
		void terminate() override;
	};

}
