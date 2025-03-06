#pragma once
/*!************************************************************************
\file   AnimationClip.h
\author Felix Ng Chin Ee, 2301432, f.ng
\para	f.ng@digipen.edu
\date   24/02/2025

\brief
This file declares the animation Clip class.
**************************************************************************/

#include <vector>
#include <memory>
#include <typeindex>
#include <utility>
#include <string>
#include "Assets.h"

namespace png {
	struct clipEventsType {
		float time;
		std::string type;
		std::string functionName;
	};


}