/* Start Header
*****************************************************************/
/*!
\file   HUDSystem.cpp
\author Soo En Serene, s.enserene, 2301500
\par    s.enserene@digipen.edu
\date   Sept 21, 2024
\brief  This file defines functions for HUD system.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

#include "HUDSystem.h"

namespace png
{
	void HUDSystem::initialize() {
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGui::StyleColorsDark();
	}

	void HUDSystem::RenderUI(audioComponentType &audio) {
		(void)audio;
		//ImGui_ImplOpenGL2_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();
		
		//Whole screen
		ImVec2 screenSize = ImGui::GetIO().DisplaySize; // Get the current display size
		ImGui::SetNextWindowSize(screenSize);
		ImGui::SetNextWindowPos(ImVec2(0, 0)); // Position at the top-left corner
		ImGui::Begin("Main Engine GUI", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize);
		ImDrawList* draw_list = ImGui::GetWindowDrawList();
		// Custom colors for the buttons
		ImU32 playButtonColor = IM_COL32(0, 200, 0, 255);  // Green color for Play
		ImU32 pauseButtonColor = IM_COL32(200, 0, 0, 255); // Red color for Pause

		// Set positions for the buttons
		ImVec2 buttonPlayPos = ImVec2(screenSize.x/2, 20); // Position for the Play button
		ImVec2 buttonPausePos = ImVec2(100, 10); // Position for the Pause button
		ImGui::SetCursorScreenPos(buttonPlayPos);
		// Customize Play Button
		ImGui::PushStyleColor(ImGuiCol_Button, playButtonColor);
		ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(0, 255, 0, 255)); // Bright green on hover
		ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(0, 180, 0, 255)); // Darker green when pressed
		if (ImGui::Button("Play")) {
			std::cout << "Play button pressed" << std::endl;
			
		}
		ImGui::PopStyleColor(3); // Pop the three style colors for Play

		ImGui::SameLine(); // Keep the next button on the same line

		// Customize Pause Button
		ImGui::PushStyleColor(ImGuiCol_Button, pauseButtonColor);
		ImGui::PushStyleColor(ImGuiCol_ButtonHovered, IM_COL32(255, 0, 0, 255)); // Bright red on hover
		ImGui::PushStyleColor(ImGuiCol_ButtonActive, IM_COL32(180, 0, 0, 255)); // Darker red when pressed
		if (ImGui::Button("Pause")) {
			std::cout << "Pause button pressed" << std::endl;
		}
		ImGui::PopStyleColor(3); // Pop the three style colors for Pause


		// Define the rectangle's position and size
		ImVec2 rectPos = ImGui::GetCursorScreenPos(); // Current cursor position
		ImVec2 rectSize = ImVec2(screenSize); // Size of the rectangle

		// Define the color
		ImU32 color = IM_COL32(0, 0, 0, 255); // Red color with full opacity

		// Draw the colored rectangle
		draw_list->AddRectFilled(ImVec2(0, 0), ImVec2(rectPos.x + rectSize.x, rectPos.y + rectSize.y), color);
		//Grey screen
		draw_list->AddRectFilled(ImVec2(screenSize.x/4, 50), ImVec2(3 * screenSize.x/4, screenSize.y/2), IM_COL32(128, 128, 128, 255));

		//if (ImGui::CollapsingHeader("Settings")) {
		//	ImGui::SliderFloat("Volume", &volume.volume, 0.0f, 1.0f);
		//}

		//if (ImGui::CollapsingHeader("Game View")) {
		//		ImGui::Text("Game Texture:");
		//		ImGui::Image(nullptr, ImVec2(800, 600));			
		//}
		 // Get the current window's draw list
		

		ImGui::End();

		ImGui::Render();
	}

}