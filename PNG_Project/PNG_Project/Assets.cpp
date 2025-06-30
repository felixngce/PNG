/* Start Header
*****************************************************************/
/*!
\file Assets.cpp
\author Yuen Harriman, harriman.yuen@digipen.edu (70%)
		Felix Ng Chin Ee, f.ng@digipen.edu, 2301432 (30%)
\par f.ng@digipen.edu
\date Sept 20, 2024
\brief This contains implementations of functions required for
managing all assets

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#include "Assets.h"
#include "Rendering.h"
#include "Audio.h"
#include "fmod_studio.hpp"
#include "fmod.hpp"
#include "fmod_errors.h"
#include "Audio.h"
#include "NewInputHandler.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
namespace png {
	namespace fs = std::filesystem;
	std::string readShaderFile(const std::string& filePath) {
		std::ifstream fileStream(filePath, std::ios::in | std::ios::binary);
		if (!fileStream) {
			throw std::runtime_error("Failed to open file: " + filePath);
		}

		std::stringstream buffer;
		buffer << fileStream.rdbuf();
		return buffer.str();
	}
	void checkShaderCompilation(GLuint shader) {
		GLint success;
		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (!success) {
			char infoLog[512];
			glGetShaderInfoLog(shader, 512, nullptr, infoLog);
			std::cerr << "ERROR: Shader Compilation Failed\n" << infoLog << std::endl;
			//pngDebug::output("ERROR: Shader Compilation Failed");

		}
	}

	void checkProgramLinking(GLuint program) {
		GLint success;
		glGetProgramiv(program, GL_LINK_STATUS, &success);
		if (!success) {
			char infoLog[512];
			glGetProgramInfoLog(program, 512, nullptr, infoLog);
			//std::cerr << "ERROR: Program Linking Failed\n" << infoLog << std::endl;
			//pngDebug::output("ERROR: Program Linking Failed");

		}
	}

	long long lastWriteTimeToUnix(const fs::path& file)
	{
		// Get last write time as file_time_type
		auto ftime = fs::last_write_time(file);

		// Convert to system_clock::time_point correctly
		auto sys_time = std::chrono::time_point_cast<std::chrono::system_clock::duration>(
			ftime - decltype(ftime)::clock::now() + std::chrono::system_clock::now()
		);

		// Extract Unix timestamp (seconds since 1970-01-01)
		return std::chrono::duration_cast<std::chrono::seconds>(
			sys_time.time_since_epoch()
		).count();
	}

	// Function to cut sprite sheet into individual sprites based on rows and columns
	void cutEqualSpriteSheet(const std::string& spriteSheetPath,const std::string& destPath, const std::string& fileName, int rows, int columns) {
		// Load the sprite sheet image
		int width, height, channels;
		unsigned char* spriteSheet = stbi_load(spriteSheetPath.c_str(), &width, &height, &channels, 0);
		if (!spriteSheet) {
			std::cerr << "Error loading sprite sheet: " << spriteSheetPath << std::endl;
			return;
		}

		// Calculate the dimensions of each sprite (assuming sprites are evenly sized)
		int spriteWidth = width / columns;
		int spriteHeight = height / rows;

		// Ensure the sprite sheet can be evenly divided by the rows and columns
		if (width % columns != 0 || height % rows != 0) {
			std::cerr << "Error: Sprite sheet dimensions are not evenly divisible by rows and columns!" << std::endl;
			stbi_image_free(spriteSheet);
			return;
		}

		// Start cutting the sprite sheet into individual sprites
		int spriteIndex = 0;
		for (int row = 0; row < rows; ++row) {
			for (int col = 0; col < columns; ++col) {
				// Calculate the starting position for the current sprite
				int xOffset = col * spriteWidth;
				int yOffset = row * spriteHeight;

				// Create a new image for this sprite
				std::vector<unsigned char> sprite(spriteWidth * spriteHeight * channels);

				// Copy the sprite's data from the sprite sheet
				for (int y = 0; y < spriteHeight; ++y) {
					for (int x = 0; x < spriteWidth; ++x) {
						int sheetIndex = ((yOffset + y) * width + (xOffset + x)) * channels;
						spriteIndex = (y * spriteWidth + x) * channels;

						for (int c = 0; c < channels; ++c) {
							sprite[spriteIndex + c] = spriteSheet[sheetIndex + c];
						}
					}
				}

				// Save the sprite to a PNG file
				std::string spriteFilename = destPath + "/" + fileName + "_" + std::to_string(spriteIndex++) + ".png";
				stbi_write_png(spriteFilename.c_str(), spriteWidth, spriteHeight, channels, sprite.data(), spriteWidth * channels);

				std::cout << "Saved: " << spriteFilename << std::endl;
			}
		}

		// Free the original sprite sheet data
		stbi_image_free(spriteSheet);
	}


	// FMOD error checking and logs them
	int audioCheck(FMOD_RESULT result) {

		if (result != FMOD_OK) {
			//
			// "FMOD ERROR " << result << std::endl;
			std::cerr << "FMOD error! (" << result << ") " << FMOD_ErrorString(result) << std::endl;
			return -1;
		}
		return 0;
	}



	void assetsBaseType::setID(assetsIDType newID) {
		assetsID = newID;
		return;
	}

	const assetsIDType& assetsBaseType::getID() {
		return assetsID;
	}

	void assetsManagerType::init() {


		//Initialize the assets map
		this->createAssetsType<assetsType<meshType>>();
		this->createAssetsType<assetsType<shaderType>>();
		this->createAssetsType<assetsType<textureType>>();
		this->createAssetsType<assetsType<spriteSheetType>>();
		this->createAssetsType<assetsType<fontType>>();
		this->createAssetsType<assetsType<audioType>>();
		this->createAssetsType<assetsType<controllerAssetType>>();
		this->createAssetsType<assetsType<animationClipAssetType>>();	

		audioCheck(FMOD::System_Create(&fmodSystem));
		//Initialise sound system with 64 channels
		audioCheck(fmodSystem->init(64, FMOD_INIT_NORMAL | FMOD_INIT_VOL0_BECOMES_VIRTUAL, nullptr));

		// Load Shaders from file
		std::vector<fs::path> shaderFiles = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/Shaders", ".vert");
		for (const fs::path& file : shaderFiles) {
			fs::path fragPath = fileManagerType::getInstance().findFileInDirectory("../Extern/Assets/Shaders", file.stem().string() + ".frag");
			this->addAsset<shaderType>(file.stem().string(), file.string(), fragPath.string());
		}


		// Load textures from file
		std::vector<fs::path> spriteFiles = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/Sprites", ".png");
		for (const fs::path& file : spriteFiles) {
			this->addAsset<textureType>(file.stem().string(), file.string());
		}

		// Load spriteSheets from file
		std::string baseSSPath = "../Extern/Assets";
		std::vector<fs::path> spriteSheetFiles = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/SpriteSheets", ".png");
		for (const fs::path& file : spriteSheetFiles) {
			//this->addAsset<spriteSheetType>(file.stem().string(), file.string());
			auto ftime = fs::last_write_time(file);

			// Convert the time to system_clock
			auto sys_time = std::chrono::system_clock::from_time_t(
				std::chrono::duration_cast<std::chrono::seconds>(ftime.time_since_epoch()).count()
			);

			// Convert to Unix timestamp (seconds since epoch)
			auto timestamp = lastWriteTimeToUnix(file);

			this->addAsset<spriteSheetType>(file.stem().string(), file.stem().string(), timestamp);

		}

		// Load text from file
		std::vector<fs::path> fontFiles = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/Font", ".ttf");
		for (const fs::path& file : fontFiles) {
			this->addAsset<fontType>(file.stem().string(), file.string());
		}

		// Load audio from file
		std::vector<fs::path> musicFiles = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/Audio/BGM", ".wav");
		for (const fs::path& file : musicFiles) {
			this->addAsset<audioType>(file.stem().string(), file.string(), audioType::BGM);

		}
		// Load audio from file
		std::vector<fs::path> sfxFiles = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/Audio/SFX", ".wav");
		for (const fs::path& file : sfxFiles) {
			this->addAsset<audioType>(file.stem().string(), file.string(), audioType::SFX);
		}

		// Load Animation Controllers from file
		std::vector<fs::path> controllerFiles = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/Animation/Controllers", ".json");
		for (const fs::path& file : controllerFiles) {
			this->addAsset<controllerAssetType>(file.stem().string(), file.string());
		}

		// Load Animation Clips from file
		std::vector<fs::path> clipFiles = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/Animation/Clips", ".json");
		for (const fs::path& file : clipFiles) {
			this->addAsset<animationClipAssetType>(file.stem().string(), file.string());
			std::cout << "Clip Name: " << file.stem().string() << std::endl;
		}

		//this->setAsset<meshType>("squareMesh", renderingSystemType::createSquareMesh());
		return;
	}


	void assetsManagerType::terminate() {
		for (std::unique_ptr<assetsBaseType>& map : assetsTypeArray) {
			map->unloadAllAssets();
		}
	}


	//Load textures
	template<>
	void assetsManagerType::loadAsset<textureType>(textureType& texture, std::string fileName) {
		GLuint textureID{};
		glGenTextures(1, &textureID);
		glBindTexture(GL_TEXTURE_2D, textureID);

		int width, height, nrChannels;
		//stbi_set_flip_vertically_on_load(true);  // Flip the image vertically
		std::cout << "Normal fileName" << fileName << std::endl;
		unsigned char* data = stbi_load(fileName.c_str(), &width, &height, &nrChannels, STBI_rgb_alpha);
		if (data) {
			GLenum format = (nrChannels == 3) ? GL_RGB : GL_RGBA;
			glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
			glGenerateMipmap(GL_TEXTURE_2D);

			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		}
		else {
			//std::cerr << "Failed to load texture: " << filename << std::endl;
			pngDebug::output("Failed to load texture");
			pngDebug::output(fileName, true);
			glDeleteTextures(1, &textureID);
			textureID = 0;
		}

		stbi_image_free(data);  // Free the loaded image

		texture.id = textureID;
		texture.width = width;
		texture.height = height;
		return;
	}

	// Load spriteSheets
	template<>
	void assetsManagerType::loadAsset<spriteSheetType>(spriteSheetType& spriteSheet, std::string fileName, std::time_t lastModifiedFileTime) {
		// Load the whole sprite sheet form file
		//loadAsset<textureType>(spriteSheet.spriteSheetTexture, fileName);

		// Pull metadata data and check for splice
		std::string spriteSheetPath = "../Extern/Assets/SpriteSheets/" + fileName + ".png";
		std::cout << "Last modified file time: " << lastModifiedFileTime << std::endl;
		spriteSheetType tempSheet{};
 		std::cout << fileName << std::endl;
		if(!fileManagerType::getInstance().doesDirectoryExist("../Extern/Assets/SpriteSheetMetaData")){
			fs::create_directory("../Extern/Assets/SpriteSheetMetaData");
		}
		fs::path metaDatapath = fileManagerType::getInstance().findFileInDirectory("../Extern/Assets/SpriteSheetMetaData", fileName + ".json");
		if (metaDatapath.empty()) {
			tempSheet.spriteSheetName = fileName;
			tempSheet.columns = 1;
			tempSheet.rows = 1;
			tempSheet.lastModifiedTime = lastModifiedFileTime;
			addMetaData<spriteSheetType>(tempSheet, fileName);
		}
		else {
			getMetaData<spriteSheetType>(tempSheet, fileName);

			if (tempSheet.lastModifiedTime == lastModifiedFileTime && fileManagerType::getInstance().doesDirectoryExist("../Extern/Assets/SlicedSprites/" + fileName)) {
				
			}
			else {
				fs::create_directory("../Extern/Assets/SlicedSprites/" + fileName);
				//cutEqualSpriteSheet(spriteSheetPath, "../Extern/Assets/SlicedSprites/" + fileName, fileName, tempSheet.rows, tempSheet.columns);
			}
		}

		//Load the spritesheet
		GLuint textureID{};
		glGenTextures(1, &textureID);
		glBindTexture(GL_TEXTURE_2D, textureID);

		int width, height, nrChannels;
		//stbi_set_flip_vertically_on_load(true);  // Flip the image vertically

		unsigned char* data = stbi_load(spriteSheetPath.c_str(), &width, &height, &nrChannels, STBI_rgb_alpha);
		if (data) {
			GLenum format = (nrChannels == 3) ? GL_RGB : GL_RGBA;
			glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
			glGenerateMipmap(GL_TEXTURE_2D);

			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		}
		else {
			//std::cerr << "Failed to load texture: " << filename << std::endl;
			pngDebug::output("Failed to load texture");
			pngDebug::output(fileName, true);
			glDeleteTextures(1, &textureID);
			textureID = 0;
		}

		stbi_image_free(data);  // Free the loaded image

		tempSheet.spriteSheetTexture.id = textureID;
		tempSheet.spriteSheetTexture.width = width;
		tempSheet.spriteSheetTexture.height = height;



		spriteSheet = tempSheet;
	}

	// Load shaders
	template<>
	void assetsManagerType::loadAsset<shaderType>(shaderType& shader, const std::string vertFile, const std::string fragFile) {

		auto vertShaderSource = readShaderFile(vertFile);
		auto fragShaderSource = readShaderFile(fragFile);

		const char* vertShader = vertShaderSource.c_str();
		const char* fragShader = fragShaderSource.c_str();


		shader.id = glCreateProgram();
		shader.vertId = glCreateShader(GL_VERTEX_SHADER);
		shader.fragId = glCreateShader(GL_FRAGMENT_SHADER);


		glShaderSource(shader.vertId, 1, &vertShader, nullptr);
		glCompileShader(shader.vertId);
		checkShaderCompilation(shader.vertId);

		glShaderSource(shader.fragId, 1, &fragShader, nullptr);
		glCompileShader(shader.fragId);
		checkShaderCompilation(shader.fragId);

		glAttachShader(shader.id, shader.vertId);
		glAttachShader(shader.id, shader.fragId);
		glLinkProgram(shader.id);
		checkProgramLinking(shader.id);

		return;
	}

	//Load audio
	template<>
	void assetsManagerType::loadAsset<audioType>(audioType& audio, std::string fileName, audioType::soundType type) {

		//InputHandler::dispatcher.registerListener(typeid(InputEvents::KeyEvent), audioKeyPress);

		FMOD_RESULT result = fmodSystem->createSound(fileName.c_str(), FMOD_DEFAULT, nullptr, &audio.sound);
		std::cout << fileName << std::endl;
		if (audioSystemType::errorCheck(result) != 0 || !audio.sound) {
			std::cerr << "Failed to load sound: " << fileName << std::endl;
		}
		//Load volume 
		audio.volume = 0.5f;
		audio.type = type;
		return;
	}

	//Load audio
	template<>
	void assetsManagerType::loadAsset<fontType>(fontType& font, std::string fileName) {
		(void)font;
		(void)fileName;
		//InputHandler::dispatcher.registerListener(typeid(InputEvents::KeyEvent), audioKeyPress);

		//std::cout << fileName << std::endl;
		//if (audioSystemType::errorCheck(result) != 0 || !audio.sound) {
		//	std::cerr << "Failed to load sound: " << fileName << std::endl;
		//}
		////Load volume 
		//audio.volume = 0.5f;
		//audio.type = type;
		return;
	}

	// Load Animation Controller
	template<>
	void assetsManagerType::loadAsset<controllerAssetType>(controllerAssetType& controller, std::string fileName) {
		// Load the animation controller from file

		std::ifstream fileStream(fileName);
		if (!fileStream) {
			throw std::runtime_error("Failed to open file: " + fileName);
		}
		
		rapidjson::Document document{};
		fileManagerType::getInstance().readJSON(fileName, document);
		
		
		//Deserializing the first tier
		serialization::deserializeAssetData(controller,document);
		if (!document["parameters"].IsArray()) {
			throw std::runtime_error("Failed to load parameters from file: " + fileName);
		}
		if (document.HasMember("parameters")) {
			rapidjson::Value& parameters = document["parameters"];
			for (rapidjson::SizeType i = 0; i < parameters.Size(); i++) {
				parameterControllerType newParam;
				serialization::deserializeAssetData(newParam, parameters[i]);
				controller.parameters.push_back(newParam);
			}
		}
		if (!document["states"].IsArray()) {
			throw std::runtime_error("Failed to load states from file: " + fileName);
		}
		if (document.HasMember("states")) {
			rapidjson::Value& states = document["states"];
			for (rapidjson::SizeType i = 0; i < states.Size(); i++) {
				stateControllerType newState;
				serialization::deserializeAssetData(newState, states[i]);
				controller.states.push_back(newState);
				std::cout << "State pos: " << newState.position.x << " " << newState.position.y << std::endl;
				//Deserializing transitions within state
				if (!states[i]["transitions"].IsArray()) {
					throw std::runtime_error("Failed to load transitions from file: " + fileName);
				}
				if (states[i].HasMember("transitions")) {
					rapidjson::Value& transitions = states[i]["transitions"];
					for (rapidjson::SizeType j = 0; j < transitions.Size(); j++) {
						transitionControllerType newTransition;
						serialization::deserializeAssetData(newTransition, transitions[j]);
						controller.states[i].transitions.push_back(newTransition);

						//Deserializing conditions within transition
						if (!transitions[j]["conditions"].IsArray()) {
							throw std::runtime_error("Failed to load conditions from file: " + fileName);
						}
						if (transitions[j].HasMember("conditions")) {
							rapidjson::Value& conditions = transitions[j]["conditions"];
							for (rapidjson::SizeType k = 0; k < conditions.Size(); k++) {
								conditionsControllerType newCondition;
								serialization::deserializeAssetData(newCondition, conditions[k]);
								controller.states[i].transitions[j].conditions.push_back(newCondition);
							}
						}
					}
				}
			}
		}
		//controller.animationController = std::make_shared<AnimationController>(jsonFile);
		return;
	}

	//Animation clip load function
	template<>
	void assetsManagerType::loadAsset<animationClipAssetType>(animationClipAssetType& animationClip, std::string fileName) {
		// Load the animation clip from file
		std::ifstream fileStream(fileName);
		if (!fileStream) {
			throw std::runtime_error("Failed to open file: " + fileName);
		}

		rapidjson::Document document{};
		fileManagerType::getInstance().readJSON(fileName, document);

		//Deserializing the first tier
		serialization::deserializeAssetData(animationClip, document);

		std::cout << "Animation state Name" << animationClip.stateName << std::endl;
		std::cout << "Animation Clip Name: " << animationClip.spriteSheetName << std::endl;
		for (int i = 0; i < animationClip.events.size(); i++) {
			std::cout << "Time: " << animationClip.events[i].time << std::endl;
			std::cout << "Type: " << animationClip.events[i].type << std::endl;
			std::cout << "Function Name: " << animationClip.events[i].functionName << std::endl;
		}
		for (int i = 0; i < animationClip.spriteMap.size(); i++) {
			std::cout << "Sprite Name: " << animationClip.spriteMap[i].first << std::endl;
			std::cout << "Time: " << animationClip.spriteMap[i].first << std::endl;
		}

		return;
	}

	template<>
	void assetsManagerType::addMetaData<spriteSheetType>(spriteSheetType& spriteSheet, std::string fileName) {
		std::string filePath = "../Extern/Assets/SpriteSheetMetadata/" + fileName + ".json";
		rapidjson::Document document;
		document.SetObject();
		rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator = document.GetAllocator();

		rapidjson::Value spriteSheetName;
		spriteSheetName.SetString(spriteSheet.spriteSheetName.c_str(), static_cast<unsigned>(spriteSheet.spriteSheetName.size()), allocator);
		document.AddMember("spriteSheetName", spriteSheetName, allocator);

		rapidjson::Value rows;
		rows.SetUint64(spriteSheet.rows);
		document.AddMember("rows", rows, allocator);

		rapidjson::Value columns;
		columns.SetUint64(spriteSheet.columns);
		document.AddMember("columns", columns, allocator);

		//auto now = std::chrono::system_clock::now();
		//std::time_t time = std::chrono::system_clock::to_time_t(now);
		rapidjson::Value lastSliced(spriteSheet.lastModifiedTime);
		document.AddMember("lastSliced", lastSliced, allocator);

		fileManagerType::getInstance().writeJSON(filePath, document);
		//Call splice function

	}

	template<>
	void assetsManagerType::getMetaData<spriteSheetType>(spriteSheetType& spriteSheet, std::string fileName) {
		std::string filePath = "../Extern/Assets/SpriteSheetMetadata/" + fileName + ".json";
		rapidjson::Document document;
		document.SetObject();
		//rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator = document.GetAllocator();

		fileManagerType::getInstance().readJSON(filePath, document);

		serialization::deserializeAssetData(spriteSheet, document);
	}

	template<>
	void assetsManagerType::editAsset<spriteSheetType>(spriteSheetType& spriteSheet, std::string fileName) {
		std::string metaFilePath = "../Extern/Assets/SpriteSheetMetaData/" + fileName + ".json";
		spriteSheetType tempSheet{};
		tempSheet = assetsManagerType::getAsset<spriteSheetType>(fileName);
		if (tempSheet.rows == spriteSheet.rows && tempSheet.columns == spriteSheet.columns) {
			return;
		}

		//Step 1: Update the metadata
		rapidjson::Document document;
		document.SetObject();
		rapidjson::Value assetJSONObj(rapidjson::kObjectType);
		rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator = document.GetAllocator();
		serialization::serializeAssetData(spriteSheet, assetJSONObj, allocator);
		document.CopyFrom(assetJSONObj, allocator);
		fileManagerType::getInstance().writeJSON(metaFilePath, document);
		getAllEditableAssets<spriteSheetType>()[fileName] = spriteSheet;

		//Step 2: Delete the sliced sprites
		fileManagerType::getInstance().deleteDirectoryRecursively("../Extern/Assets/SlicedSprites/" + fileName);

		//Step 3: Reslice the sprites
		std::string spriteSheetPath = "../Extern/Assets/SpriteSheets/" + fileName + ".png";
		fs::create_directory("../Extern/Assets/SlicedSprites/" + fileName);
		cutEqualSpriteSheet(spriteSheetPath, "../Extern/Assets/SlicedSprites/" + fileName, fileName, spriteSheet.rows, spriteSheet.columns);
		
	}

	template<>
	void assetsManagerType::editAsset<controllerAssetType>(controllerAssetType& controller, std::string fileName, std::string prevFileName) {

		if (prevFileName != fileName) {
			std::string prevFilePath = "../Extern/Assets/Animation/Controllers/" + prevFileName + ".json";
			fileManagerType::getInstance().deleteFile(prevFilePath);
		}

		std::string filePath = "../Extern/Assets/Animation/Controllers/" + fileName + ".json";
		rapidjson::Document document;
		document.SetObject();
		rapidjson::Value assetJSONObj(rapidjson::kObjectType);
		rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator = document.GetAllocator();
		serialization::serializeAssetData(controller, assetJSONObj, allocator);

		//Serialization of parameters
		rapidjson::Value parametersJSONArr(rapidjson::kArrayType);
		for (int i = 0; i < controller.parameters.size(); i++) {
			rapidjson::Value parameterObj(rapidjson::kObjectType);
			serialization::serializeAssetData(controller.parameters[i], parameterObj, allocator);
			parametersJSONArr.PushBack(parameterObj, allocator);
		}
		assetJSONObj.AddMember("parameters", parametersJSONArr, allocator);
		rapidjson::Value statesJSONArr(rapidjson::kArrayType);
		//Serialization of each state
		for (int i = 0; i < controller.states.size(); i++) {
			rapidjson::Value stateObj(rapidjson::kObjectType);
			serialization::serializeAssetData(controller.states[i], stateObj, allocator);
			rapidjson::Value transitionsJSONArr(rapidjson::kArrayType);
			//Serialization of each transition within each state
			for (int j = 0; j < controller.states[i].transitions.size(); j++) {
				rapidjson::Value transitionObj(rapidjson::kObjectType);
				serialization::serializeAssetData(controller.states[i].transitions[j], transitionObj, allocator);
				rapidjson::Value conditionsJSONArr(rapidjson::kArrayType);
				//Serialization of each condition within each transition
				for (int k = 0; k < controller.states[i].transitions[j].conditions.size(); k++) {
					rapidjson::Value conditionObj(rapidjson::kObjectType);
					serialization::serializeAssetData(controller.states[i].transitions[j].conditions[k], conditionObj, allocator);
					conditionsJSONArr.PushBack(conditionObj, allocator);
				}
				transitionObj.AddMember("conditions", conditionsJSONArr, allocator);
				transitionsJSONArr.PushBack(transitionObj, allocator);
			}
			stateObj.AddMember("transitions", transitionsJSONArr, allocator);
			statesJSONArr.PushBack(stateObj, allocator);
		}
		assetJSONObj.AddMember("states", statesJSONArr, allocator);
		document.CopyFrom(assetJSONObj, allocator);
		fileManagerType::getInstance().writeJSON(filePath, document);


		getAllEditableAssets<controllerAssetType>().erase(prevFileName);
		getAllEditableAssets<controllerAssetType>()[fileName] = controller;
	}

	template<>
	void assetsManagerType::editAsset <animationClipAssetType>(animationClipAssetType& animationClip , std::string fileName){
		std::string filePath = "../Extern/Assets/Animation/Clips/" + fileName + ".json";
		rapidjson::Document document;
		document.SetObject();
		rapidjson::Value assetJSONObj(rapidjson::kObjectType);
		rapidjson::MemoryPoolAllocator<rapidjson::CrtAllocator>& allocator = document.GetAllocator();
		serialization::serializeAssetData(animationClip, assetJSONObj, allocator);
		//if (assetJSONObj.IsObject()) {
		//	std::cout << "Serialized JSON: " << assetJSONObj.GetString() << std::endl;
		//}
		document.CopyFrom(assetJSONObj, allocator);
		fileManagerType::getInstance().writeJSON(filePath, document);

		getAllEditableAssets<animationClipAssetType>()[fileName] = animationClip;

	}


	void assetsManagerType::deleteAllTextureAssets() {
		try {
		
			const assetsIDType& assetsID = getID<textureType>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
			assetsType<textureType>* typedAsset = dynamic_cast<assetsType<textureType>*>(asset.get());

			if (typedAsset == nullptr) {
				throw std::runtime_error("Failed dynamic_cast for assets type");
			}

	
			auto& editableAssets = getAllEditableAssets<textureType>();
			editableAssets.clear();

			//std::cout << "All assets successfully deleted." << std::endl;
		}
		catch (const std::exception& e) {
			std::cerr << "Error deleting all assets: " << e.what() << std::endl;
		}
	}
	void assetsManagerType::deleteAllFontAssets() {
		try {

			const assetsIDType& assetsID = getID<fontType>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
			assetsType<fontType>* typedAsset = dynamic_cast<assetsType<fontType>*>(asset.get());

			if (typedAsset == nullptr) {
				throw std::runtime_error("Failed dynamic_cast for assets type");
			}


			auto& editableAssets = getAllEditableAssets<fontType>();
			editableAssets.clear();

			//std::cout << "All assets successfully deleted." << std::endl;
		}
		catch (const std::exception& e) {
			std::cerr << "Error deleting all assets: " << e.what() << std::endl;
		}
	}
	void assetsManagerType::deleteAllSpriteAssets() {
		try {

			const assetsIDType& assetsID = getID<spriteSheetType>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
			assetsType<spriteSheetType>* typedAsset = dynamic_cast<assetsType<spriteSheetType>*>(asset.get());

			if (typedAsset == nullptr) {
				throw std::runtime_error("Failed dynamic_cast for assets type");
			}


			auto& editableAssets = getAllEditableAssets<spriteSheetType>();
			editableAssets.clear();

			//std::cout << "All assets successfully deleted." << std::endl;
		}
		catch (const std::exception& e) {
			std::cerr << "Error deleting all assets: " << e.what() << std::endl;
		}
	}
	void assetsManagerType::deleteAllAudioAssets() {
		try {
			// Find the asset type for audio
			const assetsIDType& audioAssetsID = getID<audioType>();
			std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[audioAssetsID];
			assetsType<audioType>* typedAsset = dynamic_cast<assetsType<audioType>*>(asset.get());

			if (typedAsset == nullptr) {
				throw std::runtime_error("Failed dynamic_cast for audio assets type");
			}

			//// Unload and clear all audio assets
			//for (const auto& pair : typedAsset->getAllAssets()) {
			//	unloadAsset(pair.second); // Unload each audio asset
			//}
			auto& editableAssets = getAllEditableAssets<audioType>();
			editableAssets.clear();

			std::cout << "All audio assets successfully deleted." << std::endl;
		}
		catch (const std::exception& e) {
			std::cerr << "Error deleting all audio assets: " << e.what() << std::endl;
		}
	}

	template<>
	void assetsManagerType::loadAllAssets<audioType>() {
		// Load audio from file
		//assetsIDType assetsID = getID<audioType>();
		//std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
		//assetsType<audioType>* typedAsset = dynamic_cast<assetsType<audioType>*>(asset.get());

		//typedAsset

		std::vector<fs::path> musicFiles = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/Audio/BGM", ".wav");
		for (const fs::path& file : musicFiles) {
			this->addAsset<audioType>(file.stem().string(), file.string(), audioType::BGM);

		}
		// Load audio from file
		std::vector<fs::path> sfxFiles = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/Audio/SFX", ".wav");
		for (const fs::path& file : sfxFiles) {
			this->addAsset<audioType>(file.stem().string(), file.string(), audioType::SFX);
		}
	}


	template<>
	void assetsManagerType::loadAllAssets<spriteSheetType>() {
		// Load audio from file
		//assetsIDType assetsID = getID<audioType>();
		//std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
		//assetsType<audioType>* typedAsset = dynamic_cast<assetsType<audioType>*>(asset.get());

		//typedAsset

		std::vector<fs::path> spriteFiles = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/SpriteSheets", ".png");
		for (const fs::path& file : spriteFiles) {
			this->addAsset<spriteSheetType>(file.stem().string(), file.string());
		}


		std::vector<fs::path> textureFiles2 = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/SpriteSheets", ".jpg");
		for (const fs::path& file : textureFiles2) {
			this->addAsset<spriteSheetType>(file.stem().string(), file.string());

		}

		std::vector<fs::path> textureFiles3 = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/SpriteSheets", ".jpeg");
		for (const fs::path& file : textureFiles3) {
			this->addAsset<spriteSheetType>(file.stem().string(), file.string());

		}
		std::vector<fs::path> textureFiles4 = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/SpriteSheets", ".ico");
		for (const fs::path& file : textureFiles4) {
			this->addAsset<spriteSheetType>(file.stem().string(), file.string());

		}

	}
	template<>
	void assetsManagerType::loadAllAssets<textureType>() {
		// Load audio from file
		//assetsIDType assetsID = getID<audioType>();
		//std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
		//assetsType<audioType>* typedAsset = dynamic_cast<assetsType<audioType>*>(asset.get());

		//typedAsset

		std::vector<fs::path> textureFiles = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/Sprites", ".png");
		for (const fs::path& file : textureFiles) {
			this->addAsset<textureType>(file.stem().string(), file.string());

		}

		std::vector<fs::path> textureFiles2 = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/Sprites", ".jpg");
		for (const fs::path& file : textureFiles2) {
			this->addAsset<textureType>(file.stem().string(), file.string());

		}

		std::vector<fs::path> textureFiles3 = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/Sprites", ".jpeg");
		for (const fs::path& file : textureFiles3) {
			this->addAsset<textureType>(file.stem().string(), file.string());

		}
		std::vector<fs::path> textureFiles4 = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/Sprites", ".ico");
		for (const fs::path& file : textureFiles4) {
			this->addAsset<textureType>(file.stem().string(), file.string());

		}


	}

	template<>
	void assetsManagerType::loadAllAssets<fontType>() {
		// Load audio from file
		//assetsIDType assetsID = getID<audioType>();
		//std::unique_ptr<assetsBaseType>& asset = assetsTypeArray[assetsID];
		//assetsType<audioType>* typedAsset = dynamic_cast<assetsType<audioType>*>(asset.get());

		//typedAsset

		std::vector<fs::path> fontFiles = fileManagerType::getInstance().getFilesByExtension("../Extern/Assets/Font", ".ttf");
		for (const fs::path& file : fontFiles) {
			this->addAsset<fontType>(file.stem().string(), file.string());

		}

	}

	template<typename T>
	void unloadAsset(T&){
		throw("dont have the unload function for this asset type");
	}

	//GPU auto clean up texture so there is no explicit unload needed
	template <>
	void unloadAsset(audioType& audio) {
		audio.sound->release();

		return;
	}

	template <>
	void unloadAsset(textureType&) {

		return;
	}

	template<>
	void unloadAsset(spriteSheetType&) {
		return;
	}

	template <>
	void unloadAsset(fontType&) {

		return;
	}

	template <>
	void unloadAsset(meshType& ){
		//(void)mesh;
		//TODO: fill in the unload function
	}

	template <>
	void unloadAsset(shaderType& shader){
		glUseProgram(0);
		glDeleteProgram(shader.id);
		glDeleteShader(shader.vertId);
		glDeleteShader(shader.fragId);
		//TODO: fill in the unload function
	} 
	template<>
	void unloadAsset(controllerAssetType& controller) {
		(void)controller;
		return;
	}

	template<>
	void unloadAsset(animationClipAssetType& animationClip) {
		(void)animationClip;
		return;
	}
}