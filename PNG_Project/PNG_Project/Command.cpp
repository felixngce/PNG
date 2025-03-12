#include "Command.h"

namespace png {
	void addObjectCommandType::execute()
	{
	}
	void addObjectCommandType::undo()
	{
	}
	bool addObjectCommandType::canMerge(std::unique_ptr<baseCommandType>& otherCmd)
	{
		return false;
	}
	void addObjectCommandType::merge(std::unique_ptr<baseCommandType>& otherCmd)
	{
	}
	void deleteObjectType::execute()
	{
	}
	void deleteObjectType::undo()
	{
	}
	bool deleteObjectType::canMerge(std::unique_ptr<baseCommandType>& otherCmd)
	{
		return false;
	}
	void deleteObjectType::merge(std::unique_ptr<baseCommandType>& otherCmd)
	{
	}
}