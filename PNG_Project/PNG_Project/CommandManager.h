#include <vector>
#include <memory>

#include "Command.h"

namespace png {
	class factoryType;
	class commandManagerType {
	public:
		commandManagerType(factoryType& cf) : componentFactory{ cf }, currentIndex{-1} {};
		void addCommand(std::unique_ptr<baseCommandType> newCmd);
		void update();
		void resetCommandHistory();
		void undo();
		void redo();
	private:
		std::vector<std::unique_ptr<baseCommandType>> commandHistory;
		int	currentIndex;
	private:
		factoryType& componentFactory;
	};
}