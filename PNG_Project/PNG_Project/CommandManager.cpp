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

	
	//Checks if this assset from the history is within the assets list.
	void commandManagerType::checkCommandHistory(std::vector<std::string> texKeys, std::vector<std::string> animatorKeys, std::vector<std::string> fontPaths) {
		//addComponentCommandType.check()
		for (int i = 0; i < currentIndex && i< commandHistory.size(); i++) {
			/*textureComponentType tex = commandHistory[i]->getNewData();
			textureComponentType tex = commandHistory[i]->getOldData();
			std::string name = commandHistory[i]->check();*/
			bool found = false;
			
			switch (commandHistory[i]->getComponentType())
			{
			case ComponentType::Texture:
			{
				textureComponentType texture{};
				auto* cmd = dynamic_cast<changeComponentDataCommandType<textureComponentType>*>(commandHistory[i].get());
				if (cmd) { 
					texture = cmd->getNewData(); 
				}
				auto* cmd2 = dynamic_cast<deleteComponentCommandType<textureComponentType>*>(commandHistory[i].get());
				if (cmd2) { 
					texture = cmd2->getOldData(); 
				} 
				if (cmd || cmd2) {
					for (int j = 0; j < texKeys.size(); j++) {
						if (texture.textureName == texKeys[j])
							found = true;
					}
				}

			}
			break;
			case ComponentType::Text:
			{
				textComponentType text;
				auto* cmd = dynamic_cast<changeComponentDataCommandType<textComponentType>*>(commandHistory[i].get());
				if (cmd) { 
					text = cmd->getNewData(); 
				}
				auto* cmdDel = dynamic_cast<deleteComponentCommandType<textComponentType>*>(commandHistory[i].get());
				if (cmdDel) { 
					text = cmdDel->getOldData(); 
				}
				if (cmd || cmdDel) {
					for (int j = 0; j < fontPaths.size(); j++) {
						if (text.ttf == fontPaths[j])
							found = true;
					}
				}
			}
			break;
			case ComponentType::Animator:
			{
				animatorComponentType anim;
				auto* cmd = dynamic_cast<changeComponentDataCommandType<animatorComponentType>*>(commandHistory[i].get());
				if (cmd) { 
					anim = cmd->getNewData(); 
				}
				auto* cmdDel = dynamic_cast<deleteComponentCommandType<animatorComponentType>*>(commandHistory[i].get());
				if (cmdDel) { 
					anim = cmdDel->getOldData(); 
				}
				if (cmd || cmdDel) {
					for (int j = 0; j < animatorKeys.size(); j++) {
						if (anim.controller == animatorKeys[j])
							found = true;
					}
				}
			}
			break;
			default:
				//std::cout << "Unknown component type." << std::endl;
				found = true;
				break;
			}
			
			if (!found) {
				//Delete this command History
				delCommand(i);
			}

		}
	}
	void commandManagerType::undo(){
		if (currentIndex >= 0) {
			
			commandHistory[currentIndex--]->undo();
		}
	}
	void commandManagerType::delCommand(int index) {
		if (index >= 0 && index<commandHistory.size()) {
			commandHistory.erase(commandHistory.begin() + index);
			currentIndex--;
		}
	}
	void commandManagerType::redo(){
		if (currentIndex < static_cast<int>(commandHistory.size() - 1)) {
			commandHistory[++currentIndex]->execute();
		}
	}
}