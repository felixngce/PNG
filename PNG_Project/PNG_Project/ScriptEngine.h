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
			Initialize the object in C#. Calling the constructor in C#
		*/
		MonoObject* instantiate();
		MonoMethod* getMethod(std::string functionName, int paramCount);
		void invokeMethod(MonoMethod* method, MonoObject* object, void** param);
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
		scriptInstanceType(scriptClassType* newScriptClass, entityType entityID);
		void invokeCtorWithParam(entityType entityID);
		void invokeOnCreate();
		void invokeOnUpdate(double dt);
	private:
		scriptClassType* scriptClass;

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
			To check whether the class name provided exist in the map loaded earlier
		*/
		bool scriptExist(const std::string& fullClassName);
		/*
			Check Whether the class name exist in c#
			If yes, create an instance of the class
		*/
		void createInstance(entityType entityID, const std::string& fullClassName);
		/*
			Invoke the update function for the specific instance
		*/
		void instanceOnUpdate(entityType entityID, double dt);
	private:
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