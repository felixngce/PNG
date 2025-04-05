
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
        
        /*
        \brief
            To read text file to convert the content into std::string
        \param filepath
            the full file path for the file to be read
        \return
            content in std::string. Return empty string if failed.
        */
        std::string readFile(const std::string&);

        /*
        \brief
            To write text file to from content in string
        \param filepath
            the full file path for the file to be written
        \param content
            Content to be written into the text file
        \return
            return true if file is succesfullly written and false otherwise
        */
        bool writeFile(const std::string&, const std::string&);

		bool deleteFile(const std::string& filePath) {
			return std::filesystem::remove(filePath);  // Returns true if the file was successfully deleted, false otherwise
		}

		/*
		\brief
		    To check if the file exists
		\param filename
		    the full file path of the file to be checked
		\return
		    return true if file exists and false otherwise
		*/
        bool fileExists(const std::string& filename) {
            std::ifstream file(filename);
            return file.good();  // Returns true if the file exists and is openable
        }

		/*
		\brief
		    To create an empty file
		\param filePath
		    the full file path of the file to be created
		\return
		    return true if file is succesfullly created and false otherwise
		*/
        bool createEmptyFile(const std::string& filePath);

		/*
		\brief
		    To delete the directory and all the file in the directory
		\param dirPath
		    the full file path of the directory to be deleted
		*/
        void deleteDirectoryRecursively(const std::string& dirPath);

        /*
        \brief
            To iterate through all the file in the directory and operate the given on each of the file
        \param directory
            directory that contains the file to be iterated
        \param func
            function object that operate on each of file in the directory
        */
        void forEachFileInDirectory(const std::string& directory, const std::function<void(const std::filesystem::directory_entry&)>func);
        std::vector<std::filesystem::path> getFilesByExtension(const std::string& dirPath, const std::string& extension);
        std::filesystem::path findFileInDirectory(const std::string& dirPath, const std::string& targetFileName);
        bool doesDirectoryExist(const std::string& path);


        /*
        \brief
            It convert the rapid json buffer into string and write into the specific json file
        \param filePath
            the full file path of the JSON file
        \param document 
            buffer that hold all the content to be written into JSON file
        */
        bool writeJSON(const std::string&, const rapidjson::Document&);
        /*
        \brief
            It convert the rapid string content from the JSON file into rapidjson document
        \param filePath
            the full file path of the JSON file
        \param document
            buffer that hold all the content
        */
        bool readJSON(const std::string&, rapidjson::Document&);
        bool readShaderFile(const std::string& filePath, std::string& shader);
    private:
        fileManagerType() = default;
    };
}