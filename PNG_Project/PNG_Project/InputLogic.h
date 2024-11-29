#pragma once
#include "System.h"
#include "Factory.h"
#include "NewInputHandler.h"
namespace png {

	class inputLogicSystemType : public baseSystemType {
	public:
		inputLogicSystemType(factoryType& factoryRf) : componentFactory{ factoryRf } {}

		virtual void init() override;
		virtual void update() override;
		virtual void terminate() override;
		//void windowFocusCallback(GLFWwindow* window, int focused);
		void altTabKeyCheck(const InputEvents::Event& event);
		static bool isFocused(GLFWwindow* window);
		void isMinimiseScreen(GLFWwindow* window);

		//void processEvent(baseEventType event);

	protected:
		void addOntoEntityPos(entityType entityID, float x, float y);
		factoryType& componentFactory;
	};

	class editorInputLogicSystemType : public inputLogicSystemType {
	public:
		editorInputLogicSystemType(factoryType& factoryRf) : inputLogicSystemType{ factoryRf } {}
		void init() override;
		void update() override;
		void terminate() override;
	};

}