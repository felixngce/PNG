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
#include "Assets.h"


namespace png {
	/*
	\brief
		The base command class and the abstract function for each command
	*/
	class assetsManagerType;
	enum class ComponentType
	{
		Texture,
		Animator, 
		Text, 
		Others
	};
	class baseCommandType {
	public:
		baseCommandType(factoryType& cf) : componentFactory{ cf } {}
		virtual ~baseCommandType() = default;
		virtual void execute() = 0;
		virtual void undo() = 0;
		template <typename T>
		T getNewData();
		template <typename T>
		T getOldData();
		virtual ComponentType getComponentType() const { return ComponentType::Others; };
		//virtual std::string check() = 0;
		virtual bool canMerge(std::unique_ptr<baseCommandType>& otherCmd) = 0;
		virtual void merge(std::unique_ptr<baseCommandType>& otherCmd) = 0;
	protected:
		factoryType& componentFactory;
	};

	/*
	\brief
		Whenever component data is modified, this command should be used
	*/
	template<typename T>
	class changeComponentDataCommandType : public baseCommandType {
	public:
		/*
		\brief
			Constructor that initialize the data before and after the command, entityID
		*/
		changeComponentDataCommandType(factoryType& cf, assetsManagerType& ass, entityType entityID, T oldData, T newData) : baseCommandType(cf),
			oldData{ oldData }, newData{ newData }, entityID{ entityID } {}
		/*
		\brief
			Execute the change of component
		*/
		void execute() override {
			std::cerr << "changeComponentData executed" << std::endl;
			componentFactory.setComponent<T>(entityID, newData);
		}
		/*

		\brief
			Reverse of the execution
		*/
		void undo() override {
			std::cerr << "changeComponentData undoed" << std::endl;
			componentFactory.setComponent<T>(entityID, oldData);
		}
		ComponentType getComponentType() const 
		{
			if constexpr (std::is_same<T, textureComponentType>::value)
				return ComponentType::Texture;
			else if constexpr (std::is_same<T, textComponentType>::value)
				return ComponentType::Text;
			else if constexpr (std::is_same<T, animatorComponentType>::value)
				return ComponentType::Animator;
			else
				return ComponentType::Others;
		}
		/*
		\brief
			if the new command have the same type and from the same entity, two command will be merged. With the execption of 
			Script Component, Sprite Sheet Component
		\param otherCmd
			unique pointer of baseCommandType, the other command
		\return
			bool, true if satisfy the criteria and mergable
		*/
		bool canMerge(std::unique_ptr<baseCommandType>& otherCmd) override {
			//Check whether the same type as this cmd using dynamic cast
			changeComponentDataCommandType<T>* derivedCmd = dynamic_cast<changeComponentDataCommandType<T>*>(otherCmd.get());
			if (derivedCmd == nullptr) {
				return false;
			}
			//Dont want to merge script component cmd and sprite sheet component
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
		/*T check() override {
			std::cerr << "checkComponentCommandType executed" << std::endl;
			if constexpr (std::is_same<T, textureComponentType>::value) {
				textureComponentType texture = componentFactory.getComponentData<textureComponentType>(entityID);
				return texture.name;
			}
			if constexpr (std::is_same<T, animatorComponentType>::value) {
				animatorComponentType animator = componentFactory.getComponentData<animatorComponentType>(entityID);
				return animator;
			}

		}*/
		T getNewData() {
			return newData;
		}
		T getOldData() {
			return oldData;
		}
		/*
		\brief
			Merge the two command. newData of the later command will be used as new newData
		\param otherCmd
			unique pointer of baseCommandType, the later command
		*/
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
		/*
		\brief
			Constructor that initialize the entityID
		*/
		addComponentCommandType(factoryType& cf, assetsManagerType& ass, entityType entityID) : baseCommandType(cf), entityID{ entityID } {}
		/*
		\brief
			Execute the addition of component
		*/
		void execute() override {
			std::cerr << "addComponentCommandType executed" << std::endl;
			componentFactory.setComponent<T>(entityID, T{});
		}
		
		/*
		\brief
			Reverse of the execution
		*/
		void undo() override {
			std::cerr << "addComponentCommandType undoed" << std::endl;
			componentFactory.removeComponent<T>(entityID);
		}
		/*
		\brief
			if the new command have the same type and from the same entity, two command will be merged.
			This is to avoid dulplicate command
		\param otherCmd
			unique pointer of baseCommandType, the other command
		\return
			bool, true if satisfy the criteria and mergeable
		*/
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
		/*
		\brief
			Nothing to merge for this type of command
		\param otherCmd
			unique pointer of baseCommandType, the later command
		*/
		void merge(std::unique_ptr<baseCommandType>& otherCmd) override {
			(void)(otherCmd);
		}
		ComponentType getComponentType() const override
		{
			if constexpr (std::is_same<T, textureComponentType>::value)
				return ComponentType::Texture;
			else if constexpr (std::is_same<T, textComponentType>::value)
				return ComponentType::Text;
			else if constexpr (std::is_same<T, animatorComponentType>::value)
				return ComponentType::Animator;
			else
				return ComponentType::Others;
		}
	private:
		entityType entityID;
	};

	template <typename T>
	class deleteComponentCommandType : public baseCommandType {
	public:
		/*
		\brief
			Constructor that initialize the entityID nad the component data before component is deleted
		*/
		deleteComponentCommandType(factoryType& cf, assetsManagerType& ass, entityType entityID, T oldData) : baseCommandType(cf), entityID{ entityID }, oldData{oldData} {}
		/*
		\brief
			Execute the deletion of component
		*/
		void execute() override {
			std::cerr << "deleteComponentCommandType executed" << std::endl;
			componentFactory.removeComponent<T>(entityID);
		}
		/*
		\brief
			Reverse of the execution
		*/
		void undo() override {
			std::cerr << "deleteComponentCommandType undoed" << std::endl;
			componentFactory.setComponent<T>(entityID, oldData);
		}
		/*
		\brief
			if the new command have the same type and from the same entity, two command will be merged.
			This is to avoid dulplicate command
		\param otherCmd
			unique pointer of baseCommandType, the other command
		\return
			bool, true if satisfy the criteria and mergeable
		*/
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
		T getOldData() {
			return oldData;
		}
		/*
		\brief
			Nothing to merge for this type of command
		\param otherCmd
			unique pointer of baseCommandType, the later command
		*/
		void merge(std::unique_ptr<baseCommandType>& otherCmd) override {
			(void)(otherCmd);
		}
		ComponentType getComponentType() const override
		{
			if constexpr (std::is_same<T, textureComponentType>::value)
				return ComponentType::Texture;
			else if constexpr (std::is_same<T, textComponentType>::value)
				return ComponentType::Text;
			else if constexpr (std::is_same<T, animatorComponentType>::value)
				return ComponentType::Animator;
			else
				return ComponentType::Others;
		}
	private:
		T oldData;
		entityType entityID;
	};

	class addObjectCommandType : public baseCommandType {
	public:
		/*
		\brief
			Constructor that initialize the base command
		*/
		addObjectCommandType(factoryType& cf) : baseCommandType{ cf }, entityID{} {}
		/*
		\brief
			Execute the addition of entity and save the new entityID
		*/
		void execute() override;
		/*
		\brief
			Reverse of the execution
		*/
		void undo() override;
		/*
		\brief
			Nothing to merge for this type of command. So always return false
		\param otherCmd
			unique pointer of baseCommandType, the other command
		\return
			bool, always false
		*/
		bool canMerge(std::unique_ptr<baseCommandType>& otherCmd) override;
		/*
		\brief
			Nothing to merge for this type of command. So always return false
		\param otherCmd
			unique pointer of baseCommandType, the other command
		*/
		void merge(std::unique_ptr<baseCommandType>& otherCmd) override;
	private:
		entityType entityID;
	};

	class deleteObjectType : public baseCommandType {
	public:
		void execute() override;
		void undo() override;
		bool canMerge(std::unique_ptr<baseCommandType>& otherCmd) override;
		void merge(std::unique_ptr<baseCommandType>& otherCmd) override;
	private:

	};

}