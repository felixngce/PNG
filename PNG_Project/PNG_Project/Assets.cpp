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

namespace png {
	namespace fs = std::filesystem;
	std::vector<fs::path> getJsonFiles(const std::string& directoryPath) {
		std::vector<fs::path> jsonFiles;

		for (const auto& entry : fs::directory_iterator(directoryPath)) {
			if (fs::is_regular_file(entry) && entry.path().extension() == ".png") {
				std::cout << entry.path() << std::endl;
				jsonFiles.push_back(entry.path());
			}
		}

		return  jsonFiles;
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

		std::vector<fs::path> jsonFiles = getJsonFiles("../Extern/Assets/Sprites");
		//Load the assets from file
		this->addAsset<textureType>("bg_texture", "../Extern/Assets/Sprites/Libra_Logo.png");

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