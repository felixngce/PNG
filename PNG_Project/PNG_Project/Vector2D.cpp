/*!*************************************************************************
\file   Vector2D.cpp
\author Sherrayne Chloe Tay, tay.h, 2301535
\par    tay.h@digipen.edu
\date   03/10/2024

\brief
This file defines the Vector2DType class, which represents a 2D vector
and provides various operations such as vector addition, subtraction,
scalar multiplication, dot product, distance calculation, and geometric
calculations involving angles, reflections, and projections.

The class includes:
- Constructor and destructor for creating and managing vector objects.
- Getter and setter functions for accessing and modifying vector components.
- Operator overloads for arithmetic operations on vectors.
- Functions for calculating the magnitude, normalization, and forming vectors.
- Functions for geometric checks like parallelism and perpendicularity.
- Functions for calculating distances, angles, orthogonal projections, and reflections.

**************************************************************************/
#include "Vector2D.h"
#include <iostream>
#include <algorithm> // For std::min
#include <stdexcept>
#include <math.h>


/// Constructor definition
Vector2DType::Vector2DType(float x, float y) : x(x), y(y) {}

// Destructor definition
Vector2DType::~Vector2DType() {
    // Nothing to clean up because x and y are simple float members
    // Add custom behavior here if needed in the future use
}

// Getter for x
float Vector2DType::getX()const {
    return x;
}

// Getter for y
float Vector2DType::getY() const {
    return y;
}

// Setter for x
void Vector2DType::setX(float newX) {
    x = newX;
}

// Setter for y
void Vector2DType::setY(float newY) {
    y = newY;
}

//////////////// OPERATORS //////////////////
// Addition operator
Vector2DType Vector2DType::operator+(const Vector2DType& v) const {
    return Vector2DType(getX() + v.getX(), getY() + v.getY());
}

// Subtraction operator
Vector2DType Vector2DType::operator-(const Vector2DType& v) const {
    return Vector2DType(getX() - v.getX(), getY() - v.getY());
}

// Negate operator (unary minus)
Vector2DType Vector2DType::operator-() const {
    return Vector2DType(-getX(), -getY());
}

// Scalar Multiplication
Vector2DType Vector2DType::operator*(float scalar) const {
    return Vector2DType(getX() * scalar, getY() * scalar);
}

//Division Multiplication
Vector2DType Vector2DType::operator/(float scalar) const {
    if (scalar == 0) {
        throw std::runtime_error("Division by zero is not allowed.");
    }
    return Vector2DType(getX() / scalar, getY() / scalar);
}

// Addition assignment 
Vector2DType& Vector2DType::operator+=(const Vector2DType& v) {
    setX(getX() + v.getX());
    setY(getY() + v.getY());
    return *this;
}

// Subtraction assignment 
Vector2DType& Vector2DType::operator-=(const Vector2DType& v) {
    setX(getX() - v.getX());
    setY(getY() - v.getY());
    return *this;
}

// Scalar multiplication assignment 
Vector2DType& Vector2DType::operator*=(float scalar) {
    setX(getX() * scalar);
    setY(getY() * scalar);
    return *this;
}

// Scalar division assignment 
Vector2DType& Vector2DType::operator/=(float scalar) {
    if (scalar == 0) {
        throw std::runtime_error("Division by zero is not allowed.");
    }
    setX(getX() / scalar);
    setY(getY() / scalar);
    return *this;
}

//Equal Equal Boolean
bool Vector2DType::operator==(const Vector2DType& other) const {
    return getX() == other.getX() && getY() == other.getY();
}

//Not Equal Boolean
bool Vector2DType::operator!=(const Vector2DType& other) const {
    return !(*this == other);
}



//////////////// CALCULATIONS //////////////////
// Magnitude (length of the vector)
float Vector2DType::magnitude() const {
    // Use getX() and getY() to access x and y
    return std::sqrt(getX() * getX() + getY() * getY());
}

// Normalize the vector (unit vector)
Vector2DType Vector2DType::normalize(const Vector2DType& v) {
    float mag = v.magnitude();
    if (mag == 0) {
        throw std::runtime_error("Cannot normalize a zero vector");
    }

    return Vector2DType(v.getX() / mag, v.getY() / mag);
}

// Normal vector (perpendicular vector)
// direction vector = (x,y)
// normal vector = (-y,x)
Vector2DType Vector2DType::normalVector() const {
    // Use getX() and getY() to access x and y
    return Vector2DType(-getY(), getX());  // Rotates the vector by 90 degrees
}

// Form the vector from two points
Vector2DType Vector2DType::formVector(const Vector2DType& lineStart, const Vector2DType& lineEnd) {
    // Use operator- that already handles x and y with getter methods
    return lineEnd - lineStart;
}

// Find the midpoint of the vector
Vector2DType Vector2DType::midPoint(const Vector2DType& lineStart, const Vector2DType& lineEnd) {
    // Use getX() and getY() to access x and y
    return Vector2DType((lineStart.getX() + lineEnd.getX()) / 2,
        (lineStart.getY() + lineEnd.getY()) / 2);
}

// Dot Product of two vectors
float Vector2DType::dotProduct(const Vector2DType& lineStart, const Vector2DType& lineEnd) {
    // Use getX() and getY() to access x and y
    return (lineStart.getX() * lineEnd.getX()) + (lineStart.getY() * lineEnd.getY());
}

// Gradient of the line 
float Vector2DType::gradientOfLine(const Vector2DType& point1, const Vector2DType& point2) {
    // Use getX() and getY() to access x and y
    if (point2.getX() == point1.getX()) {
        throw std::runtime_error("Line is vertical, no gradient.");
    }

    if (point2.getY() == point1.getY()) {
        //std::cout << "Line is horizontal, gradient = 0." << std::endl;
        return 0.0f; // Explicitly return 0 for a horizontal line
    }

    // Calculate the gradient
    return (point2.getY() - point1.getY()) / (point2.getX() - point1.getX());
}

bool Vector2DType::areParallel(const Vector2DType& line1Start, const Vector2DType& line1End,
    const Vector2DType& line2Start, const Vector2DType& line2End) {
    // Calculate the direction vectors for both lines
    Vector2DType direction1 = formVector(line1Start, line1End); // (dx1, dy1)
    Vector2DType direction2 = formVector(line2Start, line2End); // (dx2, dy2)

    // Check for zero-length direction vectors
    if (direction1.magnitude() == 0 || direction2.magnitude() == 0) {
        return false; // A point cannot be parallel to anything
    }

    // Normalize the direction vectors to get unit vectors
    Vector2DType unitVector1 = normalize(direction1);
    Vector2DType unitVector2 = normalize(direction2);



    return (unitVector1 == unitVector2);
}

// Check if lines are perpendicular
bool Vector2DType::arePerpendicular(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) {
    // Calculate direction vectors for the lines
    Vector2DType direction1 = formVector(line1Start, line1End); // (dx1, dy1)
    Vector2DType direction2 = formVector(line2Start, line2End); // (dx2, dy2)

    // Check if either line is a point (zero-length vector)
    if (direction1.magnitude() == 0 || direction2.magnitude() == 0) {
        throw std::runtime_error("Either line is a point, they cannot be perpendicular.");
    }

    // Use the dot product to check for perpendicularity (dot product == 0)
    return (dotProduct(direction1, direction2) == 0.0f);
}



////////////////// ANGLE //////////////////
float Vector2DType::angle_BetweenLines(const Vector2DType& line1Start, const Vector2DType& line1End,
    const Vector2DType& line2Start, const Vector2DType& line2End) {
    // Form direction vectors for both lines
    Vector2DType direction1 = formVector(line1Start, line1End); // Vector from line1Start to line1End
    Vector2DType direction2 = formVector(line2Start, line2End); // Vector from line2Start to line2End

    // Calculate magnitudes of both direction vectors
    float magnitude1 = direction1.magnitude();
    float magnitude2 = direction2.magnitude();

    // Check for zero-length vectors to avoid division by zero
    if (magnitude1 == 0 || magnitude2 == 0) {
        throw std::runtime_error("One or both lines have zero length.");
    }

    // Calculate the cosine of the angle using the dot product
    float cosTheta = dotProduct(direction1, direction2) / (magnitude1 * magnitude2);

    // Clamp cosTheta between -1 and 1 to avoid domain errors with acos
    cosTheta = std::max(-1.0f, std::min(cosTheta, 1.0f));

    // Return the angle in radians
    return std::acos(cosTheta);
}

// Convert angle from Radians to Degrees
float Vector2DType::angle_RadtoDeg(const float angleRad) {
    return angleRad * (180.0f / M_PI_2D); // Convert radians to degrees
}

// Convert angle from Degrees to Radians
float Vector2DType::angle_DegtoRad(const float angleDeg) {
    return angleDeg * (M_PI_2D / 180.0f); // Convert degrees to radians
}



////////////////// DISTANCE //////////////////
// Compute distance between two points
float Vector2DType::distance_PointToPoint(const Vector2DType& point1, const Vector2DType& point2) {
    return std::sqrt(
        std::pow(point2.getX() - point1.getX(), 2.0f) +
        std::pow(point2.getY() - point1.getY(), 2.0f)
    );
}

// Compute distance from a point to a line segment
float Vector2DType::distance_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd) {
    // Get the projected point of the point onto the line defined by lineStart and lineEnd
    Vector2DType projectedPoint = orthogonalProjection_PointToLine(point, lineStart, lineEnd);

    // Check if the projected point is within the line segment
    if ((projectedPoint.getX() >= std::min(lineStart.getX(), lineEnd.getX()) && projectedPoint.getX() <= std::max(lineStart.getX(), lineEnd.getX())) &&
        (projectedPoint.getY() >= std::min(lineStart.getY(), lineEnd.getY()) && projectedPoint.getY() <= std::max(lineStart.getY(), lineEnd.getY()))) {
        return distance_PointToPoint(point, projectedPoint); // Return distance to the projected point
    }
    else {
        // If the projected point is outside the line segment, return the distance to the closest endpoint
        return std::min(distance_PointToPoint(point, lineStart), distance_PointToPoint(point, lineEnd));
    }
}


float Vector2DType::distance_LineToLine(const Vector2DType& line1Start, const Vector2DType& line1End,
    const Vector2DType& line2Start, const Vector2DType& line2End) {

    // Calculate the minimum distance between the line segments by checking endpoints
    float dist1 = distance_PointToLine(line1Start, line2Start, line2End);
    float dist2 = distance_PointToLine(line1End, line2Start, line2End);
    float dist3 = distance_PointToLine(line2Start, line1Start, line1End);
    float dist4 = distance_PointToLine(line2End, line1Start, line1End);

    // Return the minimum distance
    return std::min({ dist1, dist2, dist3, dist4 });
}



////////////////// ORTHOGONAL PROJECTIONS //////////////////
// Orthogonal project a point onto a line segment
Vector2DType Vector2DType::orthogonalProjection_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd) {
    Vector2DType lineVector = formVector(lineStart, lineEnd); // Direction vector of the line
    Vector2DType pointVector = formVector(lineStart, point); // Vector from line start to the point

    float lineLengthSquared = dotProduct(lineVector, lineVector);
    if (lineLengthSquared == 0) {
        throw std::runtime_error("Line is a point, no orthogonal projection.");
    }

    // Projection factor
    float t = dotProduct(pointVector, lineVector) / lineLengthSquared;

    // Clamp t to the range [0, 1] to ensure the projection falls within the line segment
    t = std::max(0.0f, std::min(t, 1.0f));

    // Return the projected point on the line segment
    return lineStart + lineVector * t;
}


////////////////// REFLECTIONS //////////////////

Vector2DType Vector2DType::reflection_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd) {
    // Compute the orthogonal projection of the point onto the line
    Vector2DType projection = orthogonalProjection_PointToLine(point, lineStart, lineEnd);

    // Calculate the reflected point using getters and setters
    float reflectedX = point.getX() + 2 * (projection.getX() - point.getX());
    float reflectedY = point.getY() + 2 * (projection.getY() - point.getY());

    // Return the reflected point as a new Vector2DType object
    return Vector2DType(reflectedX, reflectedY);
}
// Utility function to test the vector
std::string Vector2DType::vector2dTestCases() {
    std::string VectorCases = "";
        //std::cout << "\n---- Testing Cases for Vector2D ----\n";
        VectorCases+= "\n---- Testing Cases for Vector2D ----\n";
        // Create some vectors to test
        Vector2DType vec10(1.0f, 1.0f);   // First vector
        Vector2DType vec20(2.0f, 2.0f);   // Second vector (2x of vec10)
        Vector2DType vec30(3.0f, 3.0f);  // Third vector

        // Test vector addition
        Vector2DType resultAdd = vec10 + vec20;
        //std::cout << "vec10 + vec20 = (" << resultAdd.getX() << ", " << resultAdd.getY() << ")\n";

        // Test vector subtraction
        Vector2DType resultSub = vec20 - vec10;
        //std::cout << "vec20 - vec10 = (" << resultSub.getX() << ", " << resultSub.getY() << ")\n";

        // Test scalar multiplication
        Vector2DType resultMul = vec10 * 3.0f;
        //std::cout << "vec10 * 3.0 = (" << resultMul.getX() << ", " << resultMul.getY() << ")\n";

        // Test scalar division
        Vector2DType resultDiv = vec20 / 2.0f;
        //std::cout << "vec20 / 2.0 = (" << resultDiv.getX() << ", " << resultDiv.getY() << ")\n\n";

        // Test equality operator
       // std::cout << "Testing Equality Operator:\n";
        Vector2DType vecA(2.0f, 3.0f);
        Vector2DType vecB(2.0f, 3.0f);
        Vector2DType vecC(3.0f, 2.0f);
        //std::cout << "vecA == vecB: " << (vecA == vecB ? "True" : "False") << "\n"; // Expected: True
        //std::cout << "vecA != vecC: " << (vecA != vecC ? "True" : "False") << "\n\n"; // Expected: True

        // Test magnitude calculation
        //std::cout << "Testing Magnitude:\n";
        Vector2DType vecD(3.0f, 4.0f);
        //std::cout << "Magnitude of vecD (3, 4) = " << vecD.magnitude() << "\n"; // Expected: 5.0
        Vector2DType vecE(0.0f, 0.0f);
        //std::cout << "Magnitude of zero vector = " << vecE.magnitude() << "\n\n"; // Expected: 0.0

        // Test normalization
        //std::cout << "Testing Normalization:\n";
        Vector2DType vecF(3.0f, 4.0f);
        Vector2DType normalizedVec = Vector2DType::normalize(vecF);
        //std::cout << "Normalized vecF (3, 4) = (" << normalizedVec.getX() << ", " << normalizedVec.getY() << ")\n"; // Expected: (0.6, 0.8)

        try {
            Vector2DType zeroVec(0.0f, 0.0f);
            Vector2DType::normalize(zeroVec);
        }
        catch (const std::runtime_error& e) {
            //std::cout << "Normalization error: " << e.what() << "\n\n"; // Expected: Cannot normalize a zero vector
        }

        // Test normal vector calculation
        //std::cout << "Testing Normal Vector:\n";
        Vector2DType vecG(2.0f, 3.0f);
        Vector2DType normalVec = vecG.normalVector();
        //std::cout << "Normal vector of vecG (2, 3) = (" << normalVec.getX() << ", " << normalVec.getY() << ")\n\n"; // Expected: (-3, 2)


        // Test forming vector from two points
        //std::cout << "Testing Form Vector:\n";
        Vector2DType startPoint(1.0f, 1.0f);
        Vector2DType endPoint(4.0f, 5.0f);
        Vector2DType formedVec = Vector2DType::formVector(startPoint, endPoint);
        //std::cout << "Formed vector from (1, 1) to (4, 5) = (" << formedVec.getX() << ", " << formedVec.getY() << ")\n\n"; // Expected: (3, 4)

        //std::cout << "Testing Midpoint:\n";
        Vector2DType midPointVec = Vector2DType::midPoint(startPoint, endPoint);
        //std::cout << "Midpoint between (1, 1) and (4, 5) = (" << midPointVec.getX() << ", " << midPointVec.getY() << ")\n\n"; // Expected: (2.5, 3)

        // Dot Product
        //std::cout << "Testing Dot Product:\n";
        Vector2DType vecH(1.0f, 2.0f);
        Vector2DType vecI(3.0f, 4.0f);
        float dotProdResult = Vector2DType::dotProduct(vecH, vecI);
        //std::cout << "Dot product of vecH (1, 2) and vecI (3, 4) = " << dotProdResult << "\n\n"; // Expected: 11

        // Gradient of Line
        //std::cout << "Testing Gradient of Line:\n";
        Vector2DType point1(1.0f, 1.0f);
        Vector2DType point2(3.0f, 3.0f);
        float gradientResult = Vector2DType::gradientOfLine(point1, point2);
        //std::cout << "Gradient between point1 (1, 1) and point2 (3, 3) = " << gradientResult << "\n"; // Expected: 1.0

        try {
            Vector2DType point3(2.0f, 1.0f);
            Vector2DType point4(2.0f, 5.0f);
            Vector2DType::gradientOfLine(point3, point4);
        }
        catch (const std::runtime_error& e) {
            //std::cout << "Gradient error: " << e.what() << "\n\n"; // Expected: Line is vertical, no gradient.
        }

        // Are Parallel
        //std::cout << "Testing Are Parallel:\n";
        Vector2DType parallelLine1Start(0.0f, 0.0f);
        Vector2DType parallelLine1End(2.0f, 2.0f);
        Vector2DType parallelLine2Start(1.0f, 1.0f);
        Vector2DType parallelLine2End(3.0f, 3.0f);
        //std::cout << "Are parallelLine1 and parallelLine2 parallel? "
          //  << (Vector2DType::areParallel(parallelLine1Start, parallelLine1End, parallelLine2Start, parallelLine2End) ? "Yes" : "No") << "\n"; // Expected: Yes

        Vector2DType nonParallelLine3Start(0.0f, 0.0f);
        Vector2DType nonParallelLine3End(2.0f, 1.0f);
        //std::cout << "Are parallelLine1 and nonParallelLine3 parallel? "
         //   << (Vector2DType::areParallel(parallelLine1Start, parallelLine1End, nonParallelLine3Start, nonParallelLine3End) ? "Yes" : "No") << "\n\n"; // Expected: No

        // Are Perpendicular
        //std::cout << "Testing Are Perpendicular:\n";
        Vector2DType perpLine1Start(0.0f, 0.0f);
        Vector2DType perpLine1End(1.0f, 1.0f);
        Vector2DType perpLine2Start(0.0f, 1.0f);
        Vector2DType perpLine2End(1.0f, 0.0f);
        //std::cout << "Are perpLine1 and perpLine2 perpendicular? "
         //   << (Vector2DType::arePerpendicular(perpLine1Start, perpLine1End, perpLine2Start, perpLine2End) ? "Yes" : "No") << "\n"; // Expected: Yes

        Vector2DType notPerpLineStart(0.0f, 0.0f);
        Vector2DType notPerpLineEnd(1.0f, 0.0f);
        //std::cout << "Are perpLine1 and notPerpLine perpendicular? "
          //  << (Vector2DType::arePerpendicular(perpLine1Start, perpLine1End, notPerpLineStart, notPerpLineEnd) ? "Yes" : "No") << "\n\n"; // Expected: No

        try {
            Vector2DType point5(0.0f, 0.0f);
            Vector2DType point6(0.0f, 1.0f);
            Vector2DType::arePerpendicular(point5, point6, perpLine2Start, perpLine2End);
        }
        catch (const std::runtime_error& e) {
            //std::cout << "Perpendicularity error: " << e.what() << "\n\n"; // Expected: Either line is a point, they cannot be perpendicular.
        }

        // Angle Between Lines
        //std::cout << "Testing Angle Between Lines:\n";
        Vector2DType angleLine1Start(0.0f, 0.0f);
        Vector2DType angleLine1End(1.0f, 0.0f); // Horizontal line
        Vector2DType angleLine2Start(0.0f, 0.0f);
        Vector2DType angleLine2End(0.0f, 1.0f); // Vertical line
        float angleRad = Vector2DType::angle_BetweenLines(angleLine1Start, angleLine1End, angleLine2Start, angleLine2End);
        //std::cout << "Angle between angleLine1 and angleLine2 = " << angleRad * (180.0f / M_PI_2D) << " degrees\n"; // Expected: 90 degrees

        Vector2DType angleLine3Start(0.0f, 0.0f);
        Vector2DType angleLine3End(1.0f, 1.0f); // 45-degree line
        float angleRad2 = Vector2DType::angle_BetweenLines(angleLine1Start, angleLine1End, angleLine3Start, angleLine3End);
        //std::cout << "Angle between horizontal line and 45-degree line = " << angleRad2 * (180.0f / M_PI_2D) << " degrees\n"; // Expected: 45 degrees

        try {
            Vector2DType line4Start(1.0f, 1.0f);
            Vector2DType line4End(1.0f, 1.0f); // Zero-length line
            Vector2DType::angle_BetweenLines(angleLine1Start, angleLine1End, line4Start, line4End);
        }
        catch (const std::runtime_error& e) {
            //std::cout << "Angle calculation error: " << e.what() << "\n\n"; // Expected: One or both lines have zero length.
        }

        // Radians to Degrees
        //std::cout << "Testing Radians to Degrees Conversion:\n";
        float angleInRad = M_PI_2D; // 180 degrees
        float angleInDeg = Vector2DType::angle_RadtoDeg(angleInRad);
        //std::cout << "Angle in degrees (from PI radians) = " << angleInDeg << " degrees\n"; // Expected: 180 degrees

        angleInRad = 0.0f; // 0 degrees
        angleInDeg = Vector2DType::angle_RadtoDeg(angleInRad);
        //std::cout << "Angle in degrees (from 0 radians) = " << angleInDeg << " degrees\n\n"; // Expected: 0 degrees

        // Degrees to Radians
        //std::cout << "Testing Degrees to Radians Conversion:\n";
        float angleInDeg2 = 180.0f; // 180 degrees
        float angleInRad2 = Vector2DType::angle_DegtoRad(angleInDeg2);
        //std::cout << "Angle in radians (from 180 degrees) = " << angleInRad2 << " radians\n"; // Expected: PI radians

        angleInDeg2 = 0.0f; // 0 degrees
        angleInRad2 = Vector2DType::angle_DegtoRad(angleInDeg2);
        //std::cout << "Angle in radians (from 0 degrees) = " << angleInRad2 << " radians\n\n"; // Expected: 0 radians

        // Distance Between Two Points
        //std::cout << "Testing Distance Between Two Points:\n";
        Vector2DType distancePointA(0.0f, 0.0f);
        Vector2DType distancePointB(3.0f, 4.0f);
        float distanceAB = Vector2DType::distance_PointToPoint(distancePointA, distancePointB);
        //std::cout << "Distance between distancePointA (0, 0) and distancePointB (3, 4) = " << distanceAB << "\n"; // Expected: 5.0

        Vector2DType distancePointC(1.0f, 1.0f);
        Vector2DType distancePointD(1.0f, 1.0f); // Same point
        float distanceCD = Vector2DType::distance_PointToPoint(distancePointC, distancePointD);
        //std::cout << "Distance between distancePointC (1, 1) and distancePointD (1, 1) = " << distanceCD << "\n\n"; // Expected: 0.0

        // Distance from Point to Line Segment
        //std::cout << "Testing Distance from Point to Line Segment:\n";
        Vector2DType lineSegStart(0.0f, 0.0f);
        Vector2DType lineSegEnd(4.0f, 4.0f);
        Vector2DType pointE(2.0f, 1.0f); // Point above the line
        float distanceE = Vector2DType::distance_PointToLine(pointE, lineSegStart, lineSegEnd);
        //std::cout << "Distance from pointE (2, 1) to line segment = " << distanceE << "\n"; // Expected: ~0.7071

        Vector2DType pointF(5.0f, 5.0f); // Point outside the line segment
        float distanceF = Vector2DType::distance_PointToLine(pointF, lineSegStart, lineSegEnd);
        //std::cout << "Distance from pointF (5, 5) to line segment = " << distanceF << "\n\n"; // Expected: ~1.4142

        // Distance Between Two Line Segments
        //std::cout << "Testing Distance Between Two Line Segments:\n";
        Vector2DType lineSeg1Start(0.0f, 0.0f);
        Vector2DType lineSeg1End(4.0f, 4.0f);
        Vector2DType lineSeg2Start(5.0f, 0.0f);
        Vector2DType lineSeg2End(5.0f, 5.0f);
        float distanceBetweenLines = Vector2DType::distance_LineToLine(lineSeg1Start, lineSeg1End, lineSeg2Start, lineSeg2End);
        //std::cout << "Distance between lineSeg1 and lineSeg2 = " << distanceBetweenLines << "\n"; // Expected: ~1.0

        Vector2DType lineSeg3Start(1.0f, 1.0f);
        Vector2DType lineSeg3End(2.0f, 2.0f); // Overlapping with lineSeg1
        float distanceBetweenLines2 = Vector2DType::distance_LineToLine(lineSeg1Start, lineSeg1End, lineSeg3Start, lineSeg3End);
        //std::cout << "Distance between lineSeg1 and lineSeg3 (overlapping) = " << distanceBetweenLines2 << "\n\n"; // Expected: 0.0

        // Orthogonal Projection of a Point onto a Line Segment
        //std::cout << "Testing Orthogonal Projection of a Point onto a Line Segment:\n";
        Vector2DType projectionLineStart(0.0f, 0.0f);
        Vector2DType projectionLineEnd(5.0f, 5.0f);
        Vector2DType pointG(3.0f, 1.0f); // Point above the line
        Vector2DType projectedPoint = Vector2DType::orthogonalProjection_PointToLine(pointG, projectionLineStart, projectionLineEnd);
        //std::cout << "Projected point of (3, 1) onto line segment (0, 0) to (5, 5) = (" << projectedPoint.getX() << ", " << projectedPoint.getY() << ")\n\n"; // Expected: (1.5, 1.5)

        // Reflection of a Point Across a Line
        //std::cout << "Testing Reflection of a Point Across a Line:\n";
        Vector2DType reflectionPointH(2.0f, 3.0f); // Point above the line
        Vector2DType reflectedPoint = Vector2DType::reflection_PointToLine(reflectionPointH, projectionLineStart, projectionLineEnd);
        //std::cout << "Reflected point of (2, 3) across line segment (0, 0) to (4, 4) = (" << reflectedPoint.getX() << ", " << reflectedPoint.getY() << ")\n\n"; // Expected: (3, 2)

        //std::cout << "---- End of testing for Vector2D ----\n\n";
        return VectorCases;
}