
/* Start Header
*****************************************************************/
/*!
\file File.h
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
#pragma once

//This file is used for any file I/O related function and class. Reading data of an object, writing data to a file(in the future)

#include <string>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <rapidjson/document.h>
#include <functional>

namespace png {
    class fileManagerType {
    public:
        static fileManagerType& getInstance() { static fileManagerType instance; return instance; }

        std::string readFile(const std::string&);
        bool writeFile(const std::string&, const std::string&);
        void forEachFileInDirectory(const std::string& directory, const std::function<void(const std::filesystem::directory_entry&)>func);
        std::vector<std::filesystem::path> getFilesByExtension(const std::string& dirPath, const std::string& extension);
        std::filesystem::path findFileInDirectory(const std::string& dirPath, const std::string& targetFileName);
        bool writeJSON(const std::string&, const rapidjson::Document&);
        bool readJSON(const std::string&, rapidjson::Document&);
        bool readShaderFile(const std::string& filePath, std::string& shader);
    private:
        fileManagerType() = default;
    };
}