#include "Events.h"

#include "Factory.h"

namespace png {
	void eventManagerType::queueEvent(baseEventType event) {
		eventQueue.push(std::move(event));
	}

	void eventManagerType::dispatchEvent() {
		while (!eventQueue.empty()) {
			if (eventQueue.front().getCategory() | eventCategoryType::kFactoryEvent) {
				factory.processEvent(eventQueue.front());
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