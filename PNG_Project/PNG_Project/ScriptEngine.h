#include <string>
#include <mono/metadata/assembly.h>
#include <mono/jit/jit.h>

namespace png {
	struct scriptEngineDataType {
		MonoDomain* appDomain;
		MonoDomain* rootDomain;
		MonoAssembly* assembly;
		MonoImage* assemblyImage;
	};
	
	class scriptEngineType {
	public:
		static scriptEngineType& getInstance() { static scriptEngineType instance; return instance; }
		void init();
		void terminate();
	private:
		char* readBytes(const std::string& assemblyPath, uint32_t* outSize);
		MonoAssembly* loadCSharpAssembly(const std::string& assemblyPath);
		void loadClasses(MonoImage* assemblyImage);
	private:
		scriptEngineDataType scriptEngineData;
	private:
		scriptEngineType() : scriptEngineData{} {};
	};
}