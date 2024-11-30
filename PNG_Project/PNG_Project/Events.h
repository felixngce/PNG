#pragma once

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
\brief	This file declares functions used to include enum class of 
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
#include <functional>
#include <queue>
#include <memory>

namespace png {
	class factoryType;
	class sceneManagerType;

	/**************************************************************************/
	/*!
		\brief
		Enum class defining different types of events.

		\details
		Includes events such as adding or deleting objects, serializing or
		deserializing scenes, printing prefabs, and playing audio.
	 */
	 /**************************************************************************/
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

	/**************************************************************************/
	/*!
		\brief
		Enum class defining different categories of events.

		\details
		Includes factory events, render events, and scene events.
	 */
	 /**************************************************************************/
	enum eventCategoryType {
		kNone,
		kFactoryEvent = 1 << 0,
		kRenderEvent = 2 << 0,
		kSceneEvent = 3 << 0,
		kAudioEvent = 4 << 0
	};

	/**************************************************************************/
	/*!
		\brief
		Base class for handling events.

		\details
		Encapsulates an event type, category, and a callback function
		to be executed when the event is triggered.
	 */
	 /**************************************************************************/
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

	/**************************************************************************/
	/*!
		\brief
		Template base class for handling queries.

		\details
		Encapsulates a query function that can be executed to retrieve data.
	 */
	 /**************************************************************************/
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

	/**************************************************************************/
	/*!
		\brief
		The event manager class.

		\details
		Manages queuing and dispatching events, and executes queries. Interacts
		with the factory and scene manager to manage event-related operations.
	 */
	 /**************************************************************************/
	class eventManagerType {
	public:
		/**************************************************************************/
			/*!
			\brief
			Constructor to initialize the event manager with references to
			the factory and scene manager.

			\param factoryref
			Reference to the factory.

			\param scenemngRf
			Reference to the scene manager.
			*/
		/**************************************************************************/
		eventManagerType(factoryType& factoryref, sceneManagerType& scenemngRf) : factory(factoryref), sceneManager{ scenemngRf }{}
		
		/**************************************************************************/
		/*!
		\brief
		Adds an event to the event queue.

		\param event
		The event to be queued.
		*/
		/**************************************************************************/
		void queueEvent(baseEventType);
		
		/**************************************************************************/
		/*!
		\brief
		Dispatches events from the event queue by executing their callbacks.
		*/
		/**************************************************************************/
		void dispatchEvent();

		/**************************************************************************/
		/*!
		\brief
		Executes a query event.

		\tparam T
		The type of data returned by the query.

		\param queryEvent
		The query event to execute.

		\return
		The result of the query.
		*/
		/**************************************************************************/
		template <typename T>
		const T& executeQuery(baseQueryType<T> queryEvent) {
			return queryEvent.execute();
		}
	private:
		std::queue<baseEventType> eventQueue;
		factoryType& factory;
		sceneManagerType& sceneManager;
	};

}
