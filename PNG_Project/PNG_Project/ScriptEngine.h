#include <string>
#include <mono/metadata/assembly.h>

namespace png {
	class scriptEngineType {
	public:
		static scriptEngineType& getInstance() { static scriptEngineType instance; return instance; }
		void testRun();
	private:
		char* readBytes(const std::string& assemblyPath, uint32_t* outSize);
		MonoAssembly* loadCSharpAssembly(const std::string& assemblyPath);
	private:
		scriptEngineType(){};
	};
}