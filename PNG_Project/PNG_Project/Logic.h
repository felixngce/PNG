#pragma once
#include "System.h"
#include "Factory.h"
#include "ScriptConnector.h"

/*
	Logic system to update object with the script
*/
namespace png {
	class baseEventType;

	class logicSystemType : public baseSystemType {
	public:
		logicSystemType(factoryType& factoryRf) : componentFactory{ factoryRf } {}

		/**************************************************************************/
		/*!
			\brief
			Initializes the logic system.

			\details
			- Sets the system's signature to require `kPosition` and `kScript` components.
			- Initializes the script connector with the component factory.
			- Instantiates script classes for all active entities that match the signature.
			- Ensures that the script's name matches the corresponding C# class name for proper instantiation.
		 */
		 /**************************************************************************/
		void init() override;

		/**************************************************************************/
		/*!
			\brief
			Updates the logic system every frame.

			\details
			- Retrieves the elapsed time (`dt`) from the FPS control.
			- If hot script reloading is enabled, it re-instantiates script classes for all matching entities.
			- Calls the `OnUpdate` function for each script instance tied to entities that match the signature.
		 */
		 /**************************************************************************/
		void update() override;

		/**************************************************************************/
		/*!
			\brief
			Terminates the logic system.

			\details
			Placeholder function for any cleanup operations when the system is terminated.
		 */
		 /**************************************************************************/
		void terminate() override;

		/**************************************************************************/
		/*!
			\brief
			Processes an incoming event.

			\details
			Placeholder function for handling specific events that affect the logic system.
			Currently unimplemented.
		 */
		 /**************************************************************************/
		void processEvent(baseEventType event);

	private:
		factoryType& componentFactory;
	};


}
