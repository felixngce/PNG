#include "ScriptEngine.h"

#include <mono/jit/jit.h>
#include <mono/metadata/assembly.h>
#include <mono/metadata/debug-helpers.h>
#include <iostream>
#include <fstream>

namespace png {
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
			const char* errorMessage = mono_image_strerror(status);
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

	void scriptEngineType::init() {
		mono_set_assemblies_path("../Extern/mono/4.5");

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
		/*MonoAssembly* CoreAssembly = loadCSharpAssembly("../Extern/Scripts/PNG_ScriptCore.dll");
		MonoImage* assemblyImage = mono_assembly_get_image(CoreAssembly);*/

		// Cleanup
		/*mono_method_desc_free(method_desc);
		mono_jit_cleanup(domain);*/
	}

	void scriptEngineType::terminate(){
		mono_domain_set(mono_get_root_domain(), false);

		mono_domain_unload(scriptEngineData.appDomain);
		scriptEngineData.appDomain = nullptr;

		mono_jit_cleanup(scriptEngineData.rootDomain);
		scriptEngineData.rootDomain = nullptr;
	}
}