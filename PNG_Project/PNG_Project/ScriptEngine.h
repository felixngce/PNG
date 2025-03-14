/* Start Header
*****************************************************************/
/*!
\file ScriptEngine.h
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par harriman.yuen@digipen.edu
\date Nov 21, 2024
\brief This contains declaration of of the script engine, wrapper class for monoclass and monoobject

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

#include <string>
#include <memory>
#include <unordered_map>
#include <mono/metadata/assembly.h>
#include <mono/jit/jit.h>

namespace png {
	typedef std::size_t entityType;

	/*
		Wrapper class of the script class. This contain the 
	*/
	class scriptClassType {
	public:
		scriptClassType() : nameSpace{}, className{}, monoClass { nullptr }{}
		scriptClassType(const std::string& newNameSpace, const std::string& newClassName);
		MonoClass* getClass();

		/*
		\brief
			Initialize the object in C#. Calling the defualt constructor in C#
		\Return
			instance of the class in C#
		*/
		MonoObject* instantiate();
		/*
		\brief
			Find the function in C# by name and its param count
		\param functionNAme
			name of the function
		\param paramCount
			the number of parameter of the function
		\Return
			c# function that want to be found
		*/
		MonoMethod* getMethod(std::string functionName, int paramCount);
		/*
		\brief
			Invoke the C# function of the instance 
		\param method
			name of the function
		\param object
			the c# instance of the class
		\param
			pointer of the parameter
		*/
		void invokeMethod(MonoMethod* method, uint32_t gchandle, void** param);
	private:
		std::string nameSpace;
		std::string className;
		MonoClass* monoClass;
	};

	/*
		Wrapper class of the instance. This include the object's class and its method
	*/
	class scriptInstanceType {
	public:
		/*
		\brief
			initiate the entity instance.
			Invoke the default constructor of the class and intiialize all the method of the instance
		\param newScriptClass
			the C# entityType class
		\param entityID
			id the of enttiy to initialize the C# instance
		*/
		scriptInstanceType(scriptClassType* newScriptClass, entityType entityID);
		/*
		\brief 
			construct the entity with the entity ID by calling the 1 param constructor
		\param entityID
			Id of the entity
		*/
		void invokeCtorWithParam(entityType entityID);
		/*
		\brief
			Invole onCreate function in c#
		*/
		void invokeOnCreate();
		/*
		\brief
			Invole onUpdate function in c#
		\param dt
			delta time
		*/
		void invokeOnUpdate(double dt);
	private:
		scriptClassType* scriptClass;
		uint32_t gcHandle;
		MonoObject* instance = nullptr;
		MonoMethod* ctorWithParam = nullptr;
		MonoMethod* onCreateMethod = nullptr;
		MonoMethod* onUpdateMethod = nullptr;
	};
	/*
		Important data that is used by engine to initialize and operate the mono
	*/
	struct scriptEngineDataType
	{
		MonoDomain* rootDomain = nullptr;
		MonoDomain* appDomain = nullptr;

		MonoAssembly* CoreAssembly = nullptr;
		MonoImage* assemblyImage = nullptr;

		scriptClassType parentClass;

		std::unordered_map<std::string, std::unique_ptr<scriptClassType>> entityClasses;
		std::unordered_map<entityType, std::unique_ptr<scriptInstanceType>> instances;
	};
	
	class scriptEngineType {
	public:
		static scriptEngineType& getInstance() { static scriptEngineType instance; return instance; }
		/*
		\brief
			1. Initialize the root domain and app domain
			2. Set the context of the scripting engine
			3. Load the assembly file and get the image
		*/
		void init();
		/*
		\brief
			1. Clean up the root domain and app domain
			2. delete the memory
		*/
		void terminate();

		/*
		\brief
			return the assembly image
		\return
			assembly image in engineData
		*/
		MonoImage* getImage();
		/*
		\brief
			return the app domain
		\return
			appDomainin from engineData
		*/
		MonoDomain* getAppDomain();
		/*
		\brief
			return the parent class
		\return
			parent class from engineData
		*/
		scriptClassType getParentClass();

		/*
		\brief
			To check whether the class name provided exist in the map loaded earlier
		\param fullClassName
			the completed class name (eg., namespace.class)
		\return
			true if exsited and false otherwise
		*/
		bool scriptExist(const std::string& fullClassName);
		/*
		\brief
			Get all the class/ scripts for level editor. Temp option to get all the scripts
		\return
			reference to the map of the script class
		*/
		const std::unordered_map<std::string, std::unique_ptr<scriptClassType>>& getEntityClassesMap();
		/*
		\brief	
			Check Whether the class name exist in c#. If yes, create an instance of the class
			The instance will be tied with the instance of the entity ID. Invoke the onCreate
			function of the entity as well
		\param entityID
			entity ID of the targeted entity
		\param fullClassName
			the completed class name (eg., namespace.class)
		*/
		void createInstance(entityType entityID, const std::string& fullClassName);
		/*
		\brief
			Invoke the update function for the specific instance
		\param entity ID
			entity Id of the targeted entity
		\param dt
			delta time for physics update
		*/
		void instanceOnUpdate(entityType entityID, double dt);
	private:
		/*
		\brief
			helper function to read the c# assembly file
		\param assemblyPath
			c# assembly file path
		\param outSize
			size of the file
		*/
		char* readBytes(const std::string& assemblyPath, uint32_t* outSize);
		/*/
		\brief
			Helper function to load the C# IL file to C++.
		\param assemblyPath
			C# dll filepath
		\return
			Mono Assembly
		*/
		MonoAssembly* loadCSharpAssembly(const std::string& assemblyPath);
		/*
		\brief
			helper function to load entity class in C# to the script engine.
			Add all the classes into the map in engine Data
		*/
		void loadClasses();
	private:
		scriptEngineDataType scriptEngineData;

		friend class sciptClassTpye;
	private:
		scriptEngineType() : scriptEngineData{} {};
	};
}