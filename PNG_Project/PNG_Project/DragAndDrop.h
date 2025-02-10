/* Start Header
*****************************************************************/
/*!
\file   DragAndDrop.h
\author Tay Hui Shi Sherrayne Chloe, tay.h, 2301535
\par    tay.h@digipen.edu
\date   Jan 21, 2025
\brief  This file declares methods to initialize the drag-and-drop system, handle file drops,
 *       categorize and move files based on their extensions, and manage the dropped file list.
 *       It supports organizing images, audio files, fonts, and shaders into corresponding asset folders.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/
#pragma once
#ifndef DRAGANDDROP_H
#define DRAGANDDROP_H

#include <GLFW/glfw3.h>
#include <vector>
#include <string>

namespace png {

	class DragAndDrop {
	public:
		//initialize the drag and drop system
		static void init(GLFWwindow* window);


		//retrive list of dropped files
		static const std::vector<std::string>& getDroppedFiles();

		//clear the dropped files list
		void clearDroppedFiles();

		static void processDroppedFiles(const std::string& baseAssetPath);

	private:
 
		static void fileDropCallback(GLFWwindow* window, int count, const char** paths);


		//store dropped file paths
		static std::vector<std::string> droppedFiles;

	};
}

#endif DRAGANDDROP_H
