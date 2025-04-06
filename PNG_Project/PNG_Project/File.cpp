/* Start Header
*****************************************************************/
/*!
\file File.cpp
\author Yuen Harriman, Harriman.yuen@digipen.edu, 2301447 (100%)
\par Harriman.yuen@digipen.edu
\date Sept 20, 2024
\brief This contains implementations of functions required for reading 
files

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#include "File.h"

#include <iostream>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/prettywriter.h>

namespace png {


#define F_OK 0
#define R_OK 1
#define W_OK 2
#define X_OK 3
    
    int access(const std::filesystem::path& filePath, int mode) {
        auto a = std::filesystem::status(filePath).permissions();
        switch (mode) {
        case F_OK:
            return std::filesystem::perms::unknown != a ? 0 : -1;
        case R_OK:
            return (std::filesystem::perms::owner_read & a) == std::filesystem::perms::owner_read ? 0 : -1;
        case W_OK:
            return (std::filesystem::perms::owner_read & a) == std::filesystem::perms::owner_read && (std::filesystem::perms::owner_write & a) == std::filesystem::perms::owner_write ? 0 : -1;
        case X_OK:
            return (std::filesystem::perms::owner_read & a) == std::filesystem::perms::owner_read && (std::filesystem::perms::owner_exec & a) == std::filesystem::perms::owner_exec ? 0 : -1;
        default:
            return -1;
        }
    }
    std::string fileManagerType::readFile(const std::string& filePath) {
        std::ifstream is;
        is.open(filePath);
        if (!is.is_open()) {
            std::cerr << "Cant open file" << filePath << __FUNCSIG__ << std::endl;
            return "";
        }
        std::string content{};
        std::string line{};
        bool firstLine = true;
        while (std::getline(is, line)){
            if (!firstLine) {
				content += '\n';
            }
            content += line;
            firstLine = false;
        }

        is.close();

        return content;
    }

    bool fileManagerType::writeFile(const std::string& filePath, const std::string& content) {
        std::ofstream os;
        os.open(filePath);
        if (!os.is_open()) {
            std::cerr << "Cant open file" << filePath << __FUNCSIG__ << std::endl;
            return false;
        }

        os << content;
        os.close();
        return true;
    }

	bool fileManagerType::createEmptyFile(const std::string& filePath) {
		std::ofstream os;
		os.open(filePath);
		if (!os.is_open()) {
			std::cerr << "Cant open file" << filePath << __FUNCSIG__ << std::endl;
			return false;
		}

		os.close();
		return true;
	}

    void fileManagerType::deleteDirectoryRecursively(const std::string& dirPath) {
        // Check if the directory exists
        if (std::filesystem::exists(dirPath) && std::filesystem::is_directory(dirPath)) {
            // Iterate through all files and subdirectories in the directory
            for (const auto& entry : std::filesystem::directory_iterator(dirPath)) {
                const auto& path = entry.path();

                // If the entry is a directory, recursively delete it
                if (std::filesystem::is_directory(path)) {
                    deleteDirectoryRecursively(path.string());
                }
                else {
                    // If it's a file, remove it
                    std::filesystem::remove(path);
                }
            }

            // After deleting all contents, remove the directory itself
            std::filesystem::remove(dirPath);
        }
        else {
            std::cerr << "Directory does not exist: " << dirPath << std::endl;
        }
    }

    void fileManagerType::forEachFileInDirectory(const std::string& directory, const std::function<void(const std::filesystem::directory_entry&)>func) {
        for (const std::filesystem::directory_entry& file : std::filesystem::directory_iterator(directory)) {
            func(file);
        }
    }

    //Harriman: Get rid of pass vector by value
    //Harriman: Not to use auto
    std::vector<std::filesystem::path> fileManagerType::getFilesByExtension(const std::string& directoryPath, const std::string& extension) {
        std::vector<std::filesystem::path> files;

        for (const auto& entry : std::filesystem::directory_iterator(directoryPath)) {
            if (std::filesystem::is_regular_file(entry) && entry.path().extension() == extension) {
                files.push_back(entry.path());
            }
        }

        return files;
    }

    std::filesystem::path fileManagerType::findFileInDirectory(const std::string& directoryPath, const std::string& targetFileName) {
        std::filesystem::path targetPath;

        for (const auto& entry : std::filesystem::directory_iterator(directoryPath)) {
            if (std::filesystem::is_regular_file(entry) && entry.path().filename() == targetFileName) {
                targetPath = entry.path();
                break; // Exit loop once the file is found
            }
        }

        return targetPath; // Returns an empty path if not found
    }

    bool fileManagerType::doesDirectoryExist(const std::string& path) {
		return std::filesystem::exists(path) && std::filesystem::is_directory(path);
    }

    bool fileManagerType::writeJSON(const std::string& filePath, const rapidjson::Document& document) {
      
        rapidjson::StringBuffer buffer;
        rapidjson::PrettyWriter<rapidjson::StringBuffer> writer{ buffer };
        document.Accept(writer);

        return writeFile(filePath, buffer.GetString());
       
        

    }

    bool fileManagerType::readJSON(const std::string& filePath, rapidjson::Document& document) {
        std::string content = readFile(filePath);
        if (content.empty()) {
            std::cerr << "Empty File" << filePath << __FUNCSIG__ << std::endl;
            return false;
        }
        else {
            document.Parse(content.c_str());
            if (document.HasParseError()) {
                std::cerr << "JSON parsing error" << filePath << __FUNCSIG__ << std::endl;

            }
        }

        return true;

    }

    bool fileManagerType::readShaderFile(const std::string& filePath, std::string& shader) {
        std::ifstream file(filePath);
        if (!file.is_open()) {
            std::cerr << "Error opening file: " << filePath << std::endl;
            return false;
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        shader = buffer.str();
        return true;

    }
    
}