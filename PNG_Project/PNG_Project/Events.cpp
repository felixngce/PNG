/* Start Header
*****************************************************************/
/*!
\file	SystemManager.h
\author	Harriman Yuen, 2301447, harriman.yuen
		Felix Ng Chin Ee, 2301432, f.ng
		Soo En Serene, 2301500, s.enserene
\par	harriman.yuen@digipen.edu,
		f.ng@digipen.edu, s.enserene@digipen.edu
\date	30/11/2024
\
\brief	This file defines functions used to include enum class of
		different input event. class declaration of event handler
		and event dispatcher, Enum class for different event.
		Event System which control event handler and
		dispatcher (inherent from engineSystem), and other
		helper functions.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
*/
/*End Header
*****************************************************************/

// file headers
#include "Events.h"

#include "Factory.h"
#include "SceneManager.h"

namespace png {
	void eventManagerType::queueEvent(baseEventType event) {
		eventQueue.push(std::move(event));
	}

	void eventManagerType::dispatchEvent() {
		while (!eventQueue.empty()) {
			if (eventQueue.front().getCategory() | eventCategoryType::kFactoryEvent) {
				factory.processEvent(eventQueue.front());
			}
			if (eventQueue.front().getCategory() | eventCategoryType::kSceneEvent) {
				sceneManager.processEvent(eventQueue.front());
			}
			eventQueue.pop();
		}
	}

	eventType baseEventType::getType() const {
		return event;
	}

	int baseEventType::getCategory() const {
		return category;
	}

}
