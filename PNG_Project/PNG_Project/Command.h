/*!************************************************************************
\file   Command.h
\author Yuen Harriman, 2301447, harriman.yuen
\para	harriman.yuen.digipen.edu
\date   11/03/2025

\brief
This file defines different type of command for the command manager
**************************************************************************/
#include <iostream>
#include <type_traits>

#include "Factory.h"


namespace png {
	class baseCommandType {
	public:
		baseCommandType(factoryType& cf) : componentFactory{ cf } {}
		virtual ~baseCommandType() = default;
		virtual void execute() = 0;
		virtual void undo() = 0;
		virtual bool canMerge(std::unique_ptr<baseCommandType>& otherCmd) = 0;
		virtual void merge(std::unique_ptr<baseCommandType>& otherCmd) = 0;
	protected:
		factoryType& componentFactory;
	};

	template<typename T>
	class changeComponentDataCommandType : public baseCommandType {
	public:
		changeComponentDataCommandType(factoryType& cf, entityType entityID, T oldData, T newData) : baseCommandType(cf),
			oldData{ oldData }, newData{ newData }, entityID{ entityID } {}
		void execute() override {
			std::cerr << "changeComponentData executed" << std::endl;
			componentFactory.setComponent<T>(entityID, newData);
		}
		void undo() override {
			std::cerr << "changeComponentData undoed" << std::endl;
			componentFactory.setComponent<T>(entityID, oldData);
		}
		virtual bool canMerge(std::unique_ptr<baseCommandType>& otherCmd) override {
			//Check whether the same type as this cmd using dynamic cast
			changeComponentDataCommandType<T>* derivedCmd = dynamic_cast<changeComponentDataCommandType<T>*>(otherCmd.get());
			if (derivedCmd == nullptr) {
				return false;
			}
			//Dont want to merge script component cmd
			else if (std::is_same<T, scriptComponentType>::value || std::is_same<T, spriteSheetComponentType>::value) {
				return false;
			}
			else {
				if (derivedCmd->oldData == newData && derivedCmd->entityID == entityID) {
					return true;
				}
				return false;
			}
		}
		void merge(std::unique_ptr<baseCommandType>& otherCmd) override {
			changeComponentDataCommandType<T>* derivedCmd = dynamic_cast<changeComponentDataCommandType<T>*>(otherCmd.get());
			newData = derivedCmd->newData;
		}
	private:
		T oldData;
		T newData;
		entityType entityID;
	};

	template <typename T>
	class addComponentCommandType : public baseCommandType {
	public:
		addComponentCommandType(factoryType& cf, entityType entityID) : baseCommandType(cf), entityID{ entityID } {}
		void execute() override {
			std::cerr << "addComponentCommandType executed" << std::endl;
			componentFactory.setComponent<T>(entityID, T{});
		}
		void undo() override {
			std::cerr << "addComponentCommandType undoed" << std::endl;
			componentFactory.removeComponent<T>(entityID);
		}
		bool canMerge(std::unique_ptr<baseCommandType>& otherCmd) override {
			//Check whether the same type as this cmd using dynamic cast
			addComponentCommandType<T>* derivedCmd = dynamic_cast<addComponentCommandType<T>*>(otherCmd.get());
			if (derivedCmd == nullptr) {
				return false;
			}
			else {
				if (derivedCmd->entityID == entityID) {
					return true;
				}
				return false;
			}
		}
		void merge(std::unique_ptr<baseCommandType>& otherCmd) override {
			(void)(otherCmd);
		}
	private:
		entityType entityID;
	};

	template <typename T>
	class deleteComponentCommandType : public baseCommandType {
	public:
		deleteComponentCommandType(factoryType& cf, entityType entityID, T oldData) : baseCommandType(cf), entityID{ entityID }, oldData{oldData} {}
		void execute() override {
			std::cerr << "deleteComponentCommandType executed" << std::endl;
			componentFactory.removeComponent<T>(entityID);
		}
		void undo() override {
			std::cerr << "deleteComponentCommandType undoed" << std::endl;
			componentFactory.setComponent<T>(entityID, oldData);
		}
		bool canMerge(std::unique_ptr<baseCommandType>& otherCmd) override {
			//Check whether the same type as this cmd using dynamic cast
			deleteComponentCommandType<T>* derivedCmd = dynamic_cast<deleteComponentCommandType<T>*>(otherCmd.get());
			if (derivedCmd == nullptr) {
				return false;
			}
			else {
				if (derivedCmd->entityID == entityID) {
					return true;
				}
				return false;
			}
		}
		void merge(std::unique_ptr<baseCommandType>& otherCmd) override {
			(void)(otherCmd);
		}
	private:
		T oldData;
		entityType entityID;
	};

	class addObjectCommandType : public baseCommandType {
	public:
		addObjectCommandType(factoryType& cf) : baseCommandType{ cf }, entityID{} {}
		void execute() override;
		void undo() override;
		bool canMerge(std::unique_ptr<baseCommandType>& otherCmd) override;
		void merge(std::unique_ptr<baseCommandType>& otherCmd) override;
	private:
		entityType entityID;
	};

	class deleteObjectType : baseCommandType {
	public:
		void execute() override;
		void undo() override;
		bool canMerge(std::unique_ptr<baseCommandType>& otherCmd) override;
		void merge(std::unique_ptr<baseCommandType>& otherCmd) override;
	};

}