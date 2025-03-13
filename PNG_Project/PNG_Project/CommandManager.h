/*!************************************************************************
\file   CommandManager.h
\author Yuen Harriman, 2301447, harriman.yuen
\para	harriman.yuen.digipen.edu
\date   11/03/2025

\brief
This file declare the command manager, Command Manager uses Command design pattern that put 
different pattern in the editor as seperate command. Sequence of command will be stored as a
vector for redo/undo purposes.
**************************************************************************/

#include <vector>
#include <memory>

#include "Command.h"

namespace png {
	class commandManagerType {
	public:
		/*
		\brief
			Constructor. Get the reference of component factory to modify entity
		\param cf
			factoryType ref, reference to component factory
		*/
		commandManagerType(assetsManagerType& ass) : assetsManager{ass}, currentIndex { -1 } {};
		/*
		\brief
			Add the command into the vector. Function first execute the command. Command will
			then added 1 after the currentIndex position as the latest command. To tackle the
			issue where data update every frame, if the new command is the same type and data
			as the current one, two command will be merged as one
		\param newCmd
			unique pointer to the baseCommandType, the new command to be processed
		*/
		void addCommand(std::unique_ptr<baseCommandType> newCmd);
		
		
		/*
		\brief
			Called every frame. It is to check for Ctrl + Z and Ctrl + Y quick key
		*/
		void update();
		/*
		\brief
			To reset CommandHistory and the currentIndex back to default
		*/
		void resetCommandHistory();
		/*
		\brief
			To remove from CommandHistory and the currentIndex
		*/
		void delCommand(int index);
		/*
		\brief
			To remove from CommandHistory and the currentIndex
		*/
		void checkCommandHistory(std::vector<std::string>a, std::vector<std::string>b, std::vector<std::string> c);
		/*
		\brief
			Call the undo function of the current command and move the currentIndex
		*/
		void undo();
		/*
		\brief
			Call the redo function of the current command and move the currentIndex
		*/
		void redo();
	private:
		std::vector<std::unique_ptr<baseCommandType>> commandHistory;
		int	currentIndex;
	private:
		//factoryType& componentFactory;
		assetsManagerType& assetsManager;
	};
}