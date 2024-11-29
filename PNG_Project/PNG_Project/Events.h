#pragma once

#include <functional>
#include <queue>
#include <memory>

//This file is used to include enum/ class of different input event (eg. key_pressed, key released etc..),
//class declaration of event handler and event dispatcher

//Enum class for different event

//Event System which control event handler and dispatcher (inherent from engineSystem)

//Event handler

//Event Dispatcher

//Other helper function

namespace png {
	class factoryType;
	class sceneManagerType;

	enum class eventType {
		kNone,
		kAddObjectType,
		kDeleteObjectType,
		kSerializeScene,
		kDeSerializeScene,
		kTestPrintPrefab,


		kPlayAudio,
		kChangeBGMVol
	};

	enum eventCategoryType {
		kNone,
		kFactoryEvent = 1 << 0,
		kRenderEvent = 2 << 0,
		kSceneEvent = 3 << 0,
		kAudioEvent = 4 << 0
	};

	class baseEventType {
	public:
		baseEventType(eventType newEvent, int newEventCategory, std::function<void()> func) : event{ newEvent }, category{ newEventCategory }, callback{ std::move(func) } {}
		eventType getType() const;
		int getCategory() const;
		
		void execute();
	private:
		eventType event;
		int category;
		std::function<void()> callback;
	};

	template <typename T>
	class baseQueryType {
	public:
		baseQueryType(std::function<T()> func) : queryFunction{func}{}

		T execute() {
			return queryFunction();
		}
	private:
		std::function<T()> queryFunction;
	};

	class eventManagerType {
	public:
		eventManagerType(factoryType& factoryref, sceneManagerType& scenemngRf) : factory(factoryref), sceneManager{ scenemngRf }{}
		void queueEvent(baseEventType);
		void dispatchEvent();

		template <typename T>
		const T& executeQuery(baseQueryType<T> queryEvent) {
			return queryEvent.execute();
		}
	private:
		std::queue<baseEventType> eventQueue;
		factoryType& factory;
		sceneManagerType& sceneManager;
	};

	//class factoryEventType : public baseEventType {
	//public:
	//	explicit factoryEventType(eventType newEvent, std::function<void()> func) : event(newEvent), callback(std::move(func)) {}
	//	eventType getType() const override;
	//	void execute() override;
	//private:
	//	eventType event;
	//	std::function<void()> callback;
	//};

}