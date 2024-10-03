#pragma once

//This file is used for any file I/O related function and class. Reading data of an object, writing data to a file(in the future)

#include <string>
#include <fstream>
#include <rapidjson/document.h>

namespace png {
    class fileManagerType {
    public:
        static fileManagerType& getInstance() { static fileManagerType instance; return instance; }

        std::string readFile(const std::string&);
        bool writeFile(const std::string&, const std::string&);
        bool writeJSON(const std::string&, const rapidjson::Document&);
        bool readJSON(const std::string&, rapidjson::Document&);
    private:
        fileManagerType() = default;
    };
}