#include "Maths.h"
#include <random>
/*
TODOS:

//refer to matrix and vector cpp files for the definition of math =

@xiaoting
MATRIX 3x3 4x4:
constructor, 
multiply assignment and operator, 
identity matrix,
(transformation): translate, scale, rotate radian mode, rotate degree
transpose
inverse

@sherrayne
VECTOR 2D 3D:
binary operator multiply divide
normalise
lengthofvector
squarelength
sqrt??
distance
sqaured distance
dot product
cross product


*/


// rmb testing to output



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
// initialize

//class vec3 {
//public:
//	float x; // x axis
//	float y; // y axis
//	float z; // z axis
//
//	vec3(float uX, float uY, float uZ) {
//		// copy assignment
//		x = uX;
//		y = uY;
//		z = uZ;
//
//		//std::cout << "mathscpp is printing" << std::endl;
//
//	}
//};





} // end namespace png

