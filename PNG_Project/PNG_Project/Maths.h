/*!************************************************************************
\file   Maths.h
\author Felix Ng Chin Ee, 2301432, f.ng@digipen.edu
\date 27 Sep 2024

\brief
    This file declares functions for generating random integers and floating-point
    numbers within a specified range. The random number generation is achieved
    using the Mersenne Twister engine for reliable randomness and the uniform
    distribution to ensure that the numbers fall within the desired range.

\The functions consist of:
    - getRandomInt(int min, int max): Returns a random integer between the
      specified minimum and maximum values, inclusive.
    - getRandomFloat(float min, float max): Returns a random floating-point
      number between the specified minimum and maximum values.
************************************************************************/
#pragma once

#include "System.h"

#include <vector>
#include <string>
#include <iostream>

//This file is used maths library. With all maths related function and class
//Eg., matrix, vector

namespace png {
	int getRandomInt(int min, int max);
	float getRandomFloat(float min, float max);
}
