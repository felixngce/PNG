#include "Command.h"

namespace png {
	void addObjectCommandType::execute(){
		std::cerr << "add object executed" << std::endl;
		entityID = componentFactory.addEntity();
	}
	void addObjectCommandType::undo(){
		std::cerr << "add object undoed" << std::endl;
		componentFactory.removeEntity(entityID);
	}
	bool addObjectCommandType::canMerge(std::unique_ptr<baseCommandType>& otherCmd)
	{
		(void)(otherCmd);
		return false;
	}
	void addObjectCommandType::merge(std::unique_ptr<baseCommandType>& otherCmd){
		(void)(otherCmd);
	}
	void deleteObjectType::execute(){
		std::cerr << "delete object executed" << std::endl;
	}
	void deleteObjectType::undo(){
		std::cerr << "delete object undoed" << std::endl;
	}
	bool deleteObjectType::canMerge(std::unique_ptr<baseCommandType>& otherCmd)
	{
		(void)(otherCmd);
		return false;
	}
	void deleteObjectType::merge(std::unique_ptr<baseCommandType>& otherCmd){
		(void)(otherCmd);
	}

}