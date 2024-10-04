/* Start Header
*****************************************************************/
/*!
\file Assets.cpp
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
    std::string fileManagerType::readFile(const std::string& filePath) {
        std::ifstream is;
        is.open(filePath);
        if (!is.is_open()) {
            std::cerr << "Cant open file" << filePath << __FUNCSIG__ << std::endl;
            return "";
        }
        std::string content{};
        std::string line{};
        while (std::getline(is, line)){
            content += line + '\n';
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
}