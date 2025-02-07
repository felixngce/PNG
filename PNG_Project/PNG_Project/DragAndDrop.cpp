/* Start Header
*****************************************************************/
/*!
\file   DragAndDrop.cpp
\author Tay Hui Shi Sherrayne Chloe, tay.h, 2301535
\par    tay.h@digipen.edu
\date   Jan 21, 2025
\brief  This file defines methods to initialize the drag-and-drop system, handle file drops,
 *       categorize and move files based on their extensions, and manage the dropped file list.
 *       It supports organizing images, audio files, fonts, and shaders into corresponding asset folders.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#include "DragAndDrop.h"
#include <iostream>
#include <filesystem>

namespace png {

    // Define the static member
    std::vector<std::string> DragAndDrop::droppedFiles;

    /**
     * @brief Initializes the drag-and-drop functionality for a given GLFW window.
     * @param window Pointer to the GLFW window where drag-and-drop should be enabled.
     */
    void DragAndDrop::init(GLFWwindow* window) {
        glfwSetDropCallback(window, fileDropCallback);
    }

    /**
    * @brief Callback function that gets triggered when files are dropped onto the GLFW window.
    * @param window Pointer to the GLFW window where the files are dropped.
    * @param count Number of files dropped.
    * @param paths Array of file paths that were dropped.
    */
    void DragAndDrop::fileDropCallback(GLFWwindow* window, int count, const char** paths) {
        for (int i = 0; i < count; ++i) {
            droppedFiles.emplace_back(paths[i]);
            std::cout << "Dropped file: " << paths[i] << std::endl;
        }
        window;
    }

    /**
     * @brief Retrieves the list of dropped files.
     * @return A reference to the vector containing dropped file paths.
     */
    const std::vector<std::string>& DragAndDrop::getDroppedFiles() {
        return droppedFiles;
    }

    /**
     * @brief Processes the dropped files and moves them to appropriate asset folders.
     * @param baseAssetPath The base directory where categorized asset folders will be created.
     */
    void DragAndDrop::processDroppedFiles(const std::string& baseAssetPath) {
        if (DragAndDrop::droppedFiles.empty()) {
            std::cout << "No files to process." << std::endl;
            return;
        }

        for (const auto& file : DragAndDrop::droppedFiles) {
            std::filesystem::path filePath(file);
            std::string extension = filePath.extension().string();

            // Determine destination folder based on file type
            std::string targetFolder;
            if (extension == ".png" || extension == ".jpg" || extension == ".jpeg") {
                targetFolder = "Sprites";
            }
            else if (extension == ".wav" || extension == ".mp3") {
                targetFolder = "Audio";
            }
            else if (extension == ".ttf") {
                targetFolder = "Fonts";
            }
            else if (extension == ".frag" || extension == ".vert") {
                targetFolder = "Shaders";
            }
            else {
                std::cerr << "Unsupported file format!";
                continue;
            }

            // Create the target folder if it doesn't exist
            std::filesystem::path destination = std::filesystem::path(baseAssetPath) / targetFolder;
            std::filesystem::create_directories(destination);

            // Determine the destination path
            auto destinationPath = destination / filePath.filename();

            // Check for duplicate files
            if (std::filesystem::exists(destinationPath)) {
               
                    // Generate a new unique filename by appending a number
                    int copyNumber = 1;
                    std::filesystem::path newFilePath;
                    do {
                        newFilePath = destination / (filePath.stem().string() + "_copy" + std::to_string(copyNumber) + filePath.extension().string());
                        ++copyNumber;
                    } while (std::filesystem::exists(newFilePath));

                    try {
                        std::filesystem::copy(filePath, newFilePath, std::filesystem::copy_options::overwrite_existing);
                        std::cout << "Added a new copy: " << newFilePath.filename() << std::endl;
                    }
                    catch (const std::filesystem::filesystem_error& e) {
                        std::cerr << "Error copying file: " << e.what() << std::endl;
                    }
              
            }
            else {
                // No duplicate, just copy the file
                try {
                    std::filesystem::copy(filePath, destinationPath, std::filesystem::copy_options::overwrite_existing);
                    std::cout << "Moved " << filePath.filename() << " to " << destination << std::endl;
                }
                catch (const std::filesystem::filesystem_error& e) {
                    std::cerr << "Error moving file: " << e.what() << std::endl;
                }
            }

        }

        // Clear the list of dropped files after processing
        droppedFiles.clear();
    }

    /**
        *@brief Clears the list of dropped files after processing.
        */
    void DragAndDrop::clearDroppedFiles() {
        droppedFiles.clear();
    }

}