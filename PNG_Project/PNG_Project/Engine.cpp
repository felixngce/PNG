#include "Engine.h"

//temp
#include "Factory.h"
#include "Entity.h"
#include <iostream>
//#include "ImGui/imgui.h"

namespace png {
	void engine::init() {
		componentFactory.factoryInit();
		running = true;
	}
	
	void engine::run() {

		// update physics system
		physicSys.update();

		/////////////////Test////////////////////
		entityType a{};
		entityType b{};
		//Test add entity
		a = componentFactory.addEntity();
		b = componentFactory.addEntity();
		std::cout << "Component amount after add:" << componentFactory.getEntityCount() << std::endl;
		//Test add and access component
		componentFactory.setComponent<test1Type>(a, { 10,20 });
		componentFactory.setComponent<test1Type>(b, { 5,15 });
		std::vector<int> testVec{ 1,2 };
		test2Type test{ testVec };
		componentFactory.setComponent<test2Type>(b, test);
		test1Type output = componentFactory.getComponentData<test1Type>(a);
		std::cout << "a has data " << output.x << ", " << output.y << std::endl;
		output = componentFactory.getComponentData<test1Type>(b);
		test2Type output2 = componentFactory.getComponentData<test2Type>(b);
		std::cout << "b has data " << output.x << ", " << output.y << " and ";
		for (std::size_t i{}; i < output2.abc.size(); ++i) {
			std::cout << output2.abc[i] << ",";
		}
		std::cout << std::endl;
		//Test remove component
		std::cout << "After Remove component: " << std::endl;
		componentFactory.removeComponent<test2Type>(b);
		output = componentFactory.getComponentData<test1Type>(b);
		output2 = componentFactory.getComponentData<test2Type>(b); //Access causing error (because of empty vector)
		std::cout << "b has data " << output.x << ", " << output.y << " and ";
		for (std::size_t i{}; i < output2.abc.size(); ++i) {
			std::cout << output2.abc[i] << ",";
		}
		std::cout << std::endl;
		
		//Test remove entity
		std::cout << "After Remove entity: " << std::endl;
		componentFactory.removeEntity(a);
		componentFactory.removeEntity(b);
		output = componentFactory.getComponentData<test1Type>(a);
		std::cout << "a has data " << output.x << ", " << output.y << std::endl;
		std::cout << "Component amount after delete:" << componentFactory.getEntityCount() << std::endl;

		//ImGui::Begin("ImGui Debugging Window");
		//ImGui::Text("After Remove entity: \n");
		//ImGui::Text("a has data: \n");
		//ImGui::Text((std::to_string(output.x)).c_str());
		//ImGui::Text(",");
		//ImGui::Text((std::to_string(output.y)).c_str());
		//ImGui::Text("\nComponent amount after delete: ");
		//ImGui::Text((std::to_string(componentFactory.getEntityCount())).c_str());
		//ImGui::End();

		//ImGui::Render();

		////////////////////////////////////////////
		quit();
	}

	void engine::quit() {
		running = false;
	}

	bool engine::engineRunning() {
		return running;
	}


	void engineSystem::update() {

	}
}
