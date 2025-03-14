/* Start Header
*****************************************************************/
/*!
\file ScriptEngine.cpp
\author Harriman Yuen, harriman.yuen, 2301447 (100%)
\par harriman.yuen@digipen.edu
\date Nov 21, 2024
\brief This contains implementations of of the script engine, wrapper class for monoclass and monoobject

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

#include "ScriptEngine.h"

#include <mono/metadata/assembly.h>
#include <mono/metadata/mono-gc.h>
#include <mono/jit/jit.h>
#include <mono/metadata/mono-config.h>
#include <mono/metadata/debug-helpers.h>
#include <fstream>
#include <iostream>

#include "ScriptConnector.h"
#include "Debug.h"


namespace png {
	scriptClassType::scriptClassType(const std::string& newNameSpace, const std::string& newClassName) : nameSpace{ newNameSpace }, className{ newClassName } {
		monoClass = mono_class_from_name(scriptEngineType::getInstance().getImage(), nameSpace.c_str(), className.c_str());
	}

	MonoClass* scriptClassType::getClass()
	{
		return monoClass;
	}

	MonoObject* scriptClassType::instantiate() {
		MonoObject* instance = mono_object_new(scriptEngineType::getInstance().getAppDomain(), monoClass);
		mono_runtime_object_init(instance);
		if (!instance)
			std::cout << "Failed to init mono instance\n";
		return instance;
	}

	MonoMethod* scriptClassType::getMethod(std::string functionName, int paramCount) {
		return mono_class_get_method_from_name(monoClass, functionName.c_str(), paramCount);
	}

	void scriptClassType::invokeMethod(MonoMethod* method, uint32_t gchandle, void** param) {
		MonoObject* exception = nullptr;
		mono_runtime_invoke(method, mono_gchandle_get_target(gchandle), param, &exception);
		if (exception) {
			MonoString* excStr = mono_object_to_string(exception, nullptr);
			if (excStr) {
				char* excMsg = mono_string_to_utf8(excStr);
				printf("Exception: %s\n", excMsg);
				mono_free(excMsg);
			}
		}
	}

	scriptInstanceType::scriptInstanceType(scriptClassType* newScriptClass, entityType entityID) : scriptClass{ newScriptClass } {
		instance = scriptClass->instantiate();
		gcHandle = mono_gchandle_new(instance, true);
		ctorWithParam = scriptEngineType::getInstance().getParentClass().getMethod(".ctor", 1);
		onCreateMethod = scriptClass->getMethod("onCreate", 0);
		onUpdateMethod = scriptClass->getMethod("onUpdate", 1);

		invokeCtorWithParam(entityID);
	}

	void scriptInstanceType::invokeCtorWithParam(entityType entityID) {
		void* param = &entityID;
		scriptClass->invokeMethod(ctorWithParam, gcHandle, &param);
	}

	void scriptInstanceType::invokeOnCreate() {
		scriptClass->invokeMethod(onCreateMethod, gcHandle, nullptr);
	}

	void scriptInstanceType::invokeOnUpdate(double dt) {
		void* param = &dt;
		if (!instance->synchronisation && !instance->vtable) {
			std::cerr << "break" << std::endl;
		}
		scriptClass->invokeMethod(onUpdateMethod, gcHandle, &param);
	}




	void scriptEngineType::init() {
		mono_set_assemblies_path("../Extern/mono/4.5");
		// Store the root domain pointer
		scriptEngineData.rootDomain = mono_jit_init("PNG_Project_Runtime");
		if (scriptEngineData.rootDomain == nullptr) {
			throw("Failed to initialize Mono");
		}

		// Create a new app domain
		// @param domainName: Name of the domain
		// @param configFile: Config file to use
		char domainName[] = "PNG_Project_Runtime";
		scriptEngineData.appDomain = mono_domain_create_appdomain(domainName, nullptr);

		// Set the app domain as the active domain
		// @param domain: The domain to set as active
		// @param force: If true, the domain is set as the active domain even if it is not the root domain
		mono_domain_set(scriptEngineData.appDomain, true);
		scriptEngineData.CoreAssembly = loadCSharpAssembly("../Extern/Scripts/PNG_ScriptCore.dll");
		scriptEngineData.assemblyImage = mono_assembly_get_image(scriptEngineData.CoreAssembly);

		//load entity classes from c#
		loadClasses();
	}

	void scriptEngineType::terminate() {
		//mono_gc_max_generation();

		mono_domain_set(mono_get_root_domain(), false);

		mono_domain_unload(scriptEngineData.appDomain);
		scriptEngineData.appDomain = nullptr;

		mono_jit_cleanup(scriptEngineData.rootDomain);
		scriptEngineData.rootDomain = nullptr;
	}

	MonoImage* scriptEngineType::getImage()
	{
		return scriptEngineData.assemblyImage;
	}

	MonoDomain* scriptEngineType::getAppDomain()
	{
		return scriptEngineData.appDomain;
	}

	scriptClassType scriptEngineType::getParentClass()
	{
		return scriptEngineData.parentClass;
	}


	bool scriptEngineType::scriptExist(const std::string& fullClassName)
	{
		return (scriptEngineData.entityClasses.find(fullClassName) != scriptEngineData.entityClasses.end());
	}

	const std::unordered_map<std::string, std::unique_ptr<scriptClassType>>& scriptEngineType::getEntityClassesMap() {
		return scriptEngineData.entityClasses;
	}

	void scriptEngineType::createInstance(entityType entityID, const std::string& fullClassName) {
		if (scriptExist(fullClassName)) {
			scriptEngineData.instances[entityID] = std::make_unique<scriptInstanceType>(scriptEngineData.entityClasses[fullClassName].get(), entityID);
			scriptEngineData.instances[entityID].get()->invokeOnCreate();
		}
	}

	void scriptEngineType::instanceOnUpdate(entityType entityID, double dt) {
		scriptEngineData.instances[entityID].get()->invokeOnUpdate(dt);
	}

	char* scriptEngineType::readBytes(const std::string& assemblyPath, uint32_t* outSize)
	{
		std::ifstream stream(assemblyPath, std::ios::binary | std::ios::ate);

		if (!stream)
		{
			// Failed to open the file
			return nullptr;
		}

		std::streampos end = stream.tellg();
		stream.seekg(0, std::ios::beg);
		uint32_t size = static_cast<uint32_t>(end - stream.tellg());

		if (size == 0)
		{
			// File is empty
			return nullptr;
		}

		char* buffer = new char[size];
		stream.read((char*)buffer, size);
		stream.close();

		*outSize = size;
		return buffer;
	}

	MonoAssembly* scriptEngineType::loadCSharpAssembly(const std::string& assemblyPath)
	{
		uint32_t fileSize = 0;
		char* fileData = readBytes(assemblyPath, &fileSize);

		// NOTE: We can't use this image for anything other than loading the assembly because this image doesn't have a reference to the assembly
		MonoImageOpenStatus status;
		MonoImage* image = mono_image_open_from_data_full(fileData, fileSize, 1, &status, 0);

		if (status != MONO_IMAGE_OK)
		{
			//const char* errorMessage = mono_image_strerror(status);
			// Log some error message using the errorMessage data
			return nullptr;
		}

		MonoAssembly* assembly = mono_assembly_load_from_full(image, assemblyPath.c_str(), &status, 0);
		mono_image_close(image);

		// Don't forget to free the file data
		delete[] fileData;
		fileData = nullptr;
		// The pointer that returns metadata, functions etc
		return assembly;
	}

	void scriptEngineType::loadClasses() {
		const MonoTableInfo* typeDefinitionsTable = mono_image_get_table_info(scriptEngineData.assemblyImage, MONO_TABLE_TYPEDEF);
		int32_t numTypes = mono_table_info_get_rows(typeDefinitionsTable);

		for (int32_t i = 0; i < numTypes; i++)
		{
			uint32_t cols[MONO_TYPEDEF_SIZE];
			mono_metadata_decode_row(typeDefinitionsTable, i, cols, MONO_TYPEDEF_SIZE);

			const char* nameSpace = mono_metadata_string_heap(scriptEngineData.assemblyImage, cols[MONO_TYPEDEF_NAMESPACE]);
			const char* name = mono_metadata_string_heap(scriptEngineData.assemblyImage, cols[MONO_TYPEDEF_NAME]);

			MonoClass* currentMonoClass = mono_class_from_name(scriptEngineData.assemblyImage, nameSpace, name);
			//MonoClass* parentClass = mono_class_from_name(engineData->assemblyImage, "png", "entity");
			scriptEngineData.parentClass = scriptClassType("png", "entityType");


			//TODO: Check for nested struct/ class
			if (strlen(nameSpace) == 0) {
				//Debug for nested Type
				//std::cerr << "Nested Type: " << name << std::endl;
				continue;
			}
			else {
				//There will be error if there is nested struct/ class
				bool isEntity = mono_class_is_subclass_of(currentMonoClass, scriptEngineData.parentClass.getClass(), false);
				if (isEntity && currentMonoClass != scriptEngineData.parentClass.getClass()) {
					std::string nameSpaceString = nameSpace;
					std::string classNameString = name;
					std::string fullPath = nameSpaceString + "." + classNameString;
					//std::cerr << fullPath << std::endl;

					scriptEngineData.entityClasses[fullPath] = std::make_unique<scriptClassType>(nameSpaceString, classNameString);
				}
			}
		}
	}
}
