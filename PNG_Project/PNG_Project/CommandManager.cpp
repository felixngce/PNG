#include "CommandManager.h"
namespace png {
	void commandManagerType::addCommand(std::unique_ptr<baseCommandType> newCmd){
		newCmd->execute();

		//If not empty and not the last cmd
		//Remove all cmd after the currentIndex, making newCmd the latest
		if (!commandHistory.empty() && currentIndex == commandHistory.size() - 1) {
			commandHistory.erase(commandHistory.begin() + currentIndex + 1, commandHistory.end());
		}
		

		//Check whether can merge with the last cmd
		if (commandHistory.size() != 0 && commandHistory[currentIndex]->canMerge(newCmd)) {
			//merge latest cmd with the newCmd
			commandHistory[currentIndex]->merge(newCmd);
		}
		else {
			commandHistory.emplace_back(std::move(newCmd));
			currentIndex++;
		}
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