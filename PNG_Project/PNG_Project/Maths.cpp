/*!************************************************************************
\file   Maths.cpp
\author Felix Ng Chin Ee, 2301432, f.ng@digipen.edu
\date 27 Sep 2024

\brief
    This file contains functions for generating random integers and floating-point
    numbers within a specified range. The random number generation is achieved
    using the Mersenne Twister engine for reliable randomness and the uniform
    distribution to ensure that the numbers fall within the desired range.

\The functions consist of:
    - getRandomInt(int min, int max): Returns a random integer between the
      specified minimum and maximum values, inclusive.
    - getRandomFloat(float min, float max): Returns a random floating-point
      number between the specified minimum and maximum values.
************************************************************************/
#include "Maths.h"
#include <random>

namespace png
{

	int getRandomInt(int min, int max) {
        // Create a random device to seed the random number engine
        std::random_device rd;

        // Use a Mersenne Twister engine for randomness
        std::mt19937 gen(rd());

        // Create a uniform distribution in the range [min, max]
        std::uniform_int_distribution<int> dis(min, max);

        // Return a random number within the range
        return dis(gen);
	}

    float getRandomFloat(float min, float max) {
		// Create a random device to seed the random number engine
		std::random_device rd;

		// Use a Mersenne Twister engine for randomness
		std::mt19937 gen(rd());

		// Create a uniform distribution in the range [min, max]
		std::uniform_real_distribution<float> dis(min, max);

		// Return a random number within the range
		return dis(gen);
    }


} // end namespace png

