#include "CommandManager.h"
#include "NewInputHandler.h"
namespace png {
	void commandManagerType::addCommand(std::unique_ptr<baseCommandType> newCmd){
		newCmd->execute();

		//If not empty and not the last cmd
		//Remove all cmd after the currentIndex, making newCmd the latest
		if (!commandHistory.empty() && currentIndex <= static_cast<int>(commandHistory.size() - 1)) {
			commandHistory.erase(commandHistory.begin() + (currentIndex + 1), commandHistory.end());
		}

		//Check whether can merge with the last cmd
		if (!commandHistory.empty() && commandHistory[currentIndex]->canMerge(newCmd)) {
			//merge latest cmd with the newCmd
			commandHistory[currentIndex]->merge(newCmd);
			std::cerr << "merge" << std::endl;
		}
		else {
			commandHistory.emplace_back(std::move(newCmd));
			currentIndex++;
		}
	}
	void commandManagerType::update(){
		if ((InputEvents::KeyEvent::isKeyPressed(GLFW_KEY_LEFT_CONTROL) || InputEvents::KeyEvent::isKeyPressed(GLFW_KEY_RIGHT_CONTROL)) && InputEvents::KeyEvent::isKeyClicked(GLFW_KEY_Z)) {
			std::cerr << "undo" << std::endl;
			undo();
		}
		else if ((InputEvents::KeyEvent::isKeyPressed(GLFW_KEY_LEFT_CONTROL) || InputEvents::KeyEvent::isKeyPressed(GLFW_KEY_RIGHT_CONTROL)) && InputEvents::KeyEvent::isKeyClicked(GLFW_KEY_Y)) {
			std::cerr << "Redo" << std::endl;
			redo();
		}
	}
	void commandManagerType::resetCommandHistory(){
		commandHistory.clear();
		currentIndex = -1;
	}
	void commandManagerType::undo(){
		if (currentIndex >= 0) {
			commandHistory[currentIndex--]->undo();
		}
	}
	void commandManagerType::redo(){
		if (currentIndex < static_cast<int>(commandHistory.size() - 1)) {
			commandHistory[++currentIndex]->execute();
		}
	}
}