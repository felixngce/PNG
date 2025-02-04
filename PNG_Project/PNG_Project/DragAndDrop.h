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
