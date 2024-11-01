/* Start Header
*****************************************************************/
/*!
\file Assets.cpp
\author Felix Ng Chin Ee, f.ng@digipen.edu, 2301432 (100%)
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

namespace png {
	namespace fs = std::filesystem;

	std::vector<fs::path> getFilesByExtension(const std::string& directoryPath, const std::string& extension) {
		std::vector<fs::path> files;

		for (const auto& entry : fs::directory_iterator(directoryPath)) {
			if (fs::is_regular_file(entry) && entry.path().extension() == extension) {
				files.push_back(entry.path());
			}
		}

		return files;
	}

	fs::path findFileInDirectory(const std::string& directoryPath, const std::string& targetFileName) {
		fs::path targetPath;

		for (const auto& entry : fs::directory_iterator(directoryPath)) {
			if (fs::is_regular_file(entry) && entry.path().filename() == targetFileName) {
				targetPath = entry.path();
				break; // Exit loop once the file is found
			}
		}

		return targetPath; // Returns an empty path if not found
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

		// Load textures from file
		std::vector<fs::path> spriteFiles = getFilesByExtension("../Extern/Assets/Sprites", ".png");
		for (const fs::path& file : spriteFiles) {
			std::cout << file.filename().string() << std::endl;
			this->addAsset<textureType>(file.stem().string(), file.string());
		}

		// Load Shaders from file
		std::vector<fs::path> shaderFiles = getFilesByExtension("../Extern/Assets/Shaders", ".vert");
		for (const fs::path& file : shaderFiles) {
			fs::path fragPath = findFileInDirectory("../Extern/Assets/Shaders", file.stem().string() + ".frag");
			shaderType shader;
			this->addAsset<shaderType>(file.stem().string(), file.string(), fragPath.string());
		}



		//this->setAsset<meshType>("squareMesh", renderingSystemType::createSquareMesh());
		return;
	}



	void assetsManagerType::terminate(){
		for (std::unique_ptr<assetsBaseType>& map : assetsTypeArray) {
			map->unloadAllAssets();
		}
	}


	//template specialization for loadAsset function
	template<>
	void assetsManagerType::loadAsset<textureType>(textureType& texture, std::string fileName) {
		GLuint textureID{};
		glGenTextures(1, &textureID);
		glBindTexture(GL_TEXTURE_2D, textureID);

		int width, height, nrChannels;
		//stbi_set_flip_vertically_on_load(true);  // Flip the image vertically

		unsigned char* data = stbi_load(fileName.c_str(), &width, &height, &nrChannels, 0);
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
		return;
	}

	// Load shaders
	template<>
	void assetsManagerType::loadAsset<shaderType>(shaderType& shader, std::string vertFile, std::string fragFile) {
		


		return;
	}

	//Overload function for unloading asset
	
	template<typename T>
	void unloadAsset(T&){
		throw("dont have the unload function for this asset type");
	}

	//GPU auto clean up texture so there is no explicit unload needed
	template <>
	void unloadAsset(textureType&) {

		return;
	}

	template <>
	void unloadAsset(meshType& mesh){
		//TODO: fill in the unload function
	}

	template <>
	void unloadAsset(shaderType& shader){
		//TODO: fill in the unload function
	}
}