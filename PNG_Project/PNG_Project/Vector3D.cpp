/*!************************************************************************
\file   Vector3D.cpp
\author Sherrayne Chloe Tay, tay.h, 2301535
\par    tay.h@digipen.edu
\date   01/10/2024

\brief
This file implements the Vector3DType class, which provides various 3D vector
operations and geometric calculations.

The class supports operations such as:
- Vector addition, subtraction, scalar multiplication, and division.
- Dot product, cross product, and vector magnitude.
- Orthogonal projections of points onto lines and planes.
- Reflection of points about lines and planes.
- Calculation of angles between lines and planes.
- Calculation of distances between points, lines, and planes.
- Checking if lines and planes are parallel or perpendicular.

The file also provides several utility functions for testing vector operations.

**************************************************************************/

#include "Vector3D.h"
#include <math.h>
#include <iostream>
#include <algorithm> // For std::min
#include <stdexcept>

// Constructor implementation
Vector3DType::Vector3DType(float x, float y, float z) : x(x), y(y), z(z) {}

// Destructor definition
Vector3DType::~Vector3DType() {
    // Nothing to clean up because x and y are simple float members
    // Add custom behavior here if needed in the future use
}

// Getter for x
float Vector3DType::getX()const {
    return x;
}

// Getter for y
float Vector3DType::getY() const {
    return y;
}

// Getter for z
float Vector3DType::getZ() const {
    return z;
}

// Setter for x
void Vector3DType::setX(float newX) {
    x = newX;
}

// Setter for y
void Vector3DType::setY(float newY) {
    y = newY;
}

// Setter for z
void Vector3DType::setZ(float newZ) {
    z = newZ;
}

// Addition operator implementation
Vector3DType Vector3DType::operator+(const Vector3DType& other) const {
    return Vector3DType(this->getX() + other.getX(),
        this->getY() + other.getY(),
        this->getZ() + other.getZ());
}

// Subtraction operator implementation
Vector3DType Vector3DType::operator-(const Vector3DType& other) const {
    return Vector3DType(this->getX() - other.getX(),
        this->getY() - other.getY(),
        this->getZ() - other.getZ());
}

// Unary negation operator
Vector3DType Vector3DType::operator-() const {
    return Vector3DType(-getX(), -getY(), -getZ());
}

// Scalar multiplication operator implementation
Vector3DType Vector3DType::operator*(float scalar) const {
    return Vector3DType(this->getX() * scalar,
        this->getY() * scalar,
        this->getZ() * scalar);
}

// Scalar division operator implementation
Vector3DType Vector3DType::operator/(float scalar) const {
    if (scalar == 0.0f) {
        throw std::invalid_argument("Math Error, division by zero.");
    }
    return Vector3DType(this->getX() / scalar,
        this->getY() / scalar,
        this->getZ() / scalar);
}

//Addition assignment operator
Vector3DType& Vector3DType::operator+=(const Vector3DType& other) {
    this->setX(this->getX() + other.getX());
    this->setY(this->getY() + other.getY());
    this->setZ(this->getZ() + other.getZ());
    return *this;
}

//Subtraction assignment operator
Vector3DType& Vector3DType::operator-=(const Vector3DType& other) {
    this->setX(this->getX() - other.getX());
    this->setY(this->getY() - other.getY());
    this->setZ(this->getZ() - other.getZ());
    return *this;
}

// Scalar multiplication assignment operator
Vector3DType& Vector3DType::operator*=(float scalar) {
    this->setX(this->getX() * scalar);
    this->setY(this->getY() * scalar);
    this->setZ(this->getZ() * scalar);
    return *this;
}

//Scalar division assignment operator
Vector3DType& Vector3DType::operator/=(float scalar) {
    if (scalar == 0.0f) {
        throw std::invalid_argument("Math Error, division by zero.");
    }
    this->setX(this->getX() / scalar);
    this->setY(this->getY() / scalar);
    this->setZ(this->getZ() / scalar);
    return *this;
}

//Equal Equal Boolean
bool Vector3DType::operator==(const Vector3DType& other) const {
    return ((this->getX() == other.getX()) &&
        (this->getY() == other.getY()) &&
        (this->getZ() == other.getZ()));
}

//Not Equal Boolean
bool Vector3DType::operator!=(const Vector3DType& other) const {
    return !(*this == other);
}


////////////////// CALCULATIONS //////////////////
// Magnitude (length of the vector)

float Vector3DType::magnitude() const {
    return std::sqrt(getX() * getX() +
        getY() * getY() +
        getZ() * getZ());
}

// Normalize the vector (Standard Unit Vector)

Vector3DType Vector3DType::normalize(const Vector3DType& v) {
    float mag = v.magnitude();
    if (mag == 0.0f) {
        throw std::invalid_argument("Cannot normalize a zero-length vector.");
    }
    return Vector3DType(v.getX() / mag,
        v.getY() / mag,
        v.getZ() / mag);
}


// Comuting the normal of a Plane using 3 points (2 direction vectors)

Vector3DType Vector3DType::normalVector_Plane(const Vector3DType& point1, const Vector3DType& point2, const Vector3DType& point3) {
    Vector3DType v1 = point2 - point1; // Vector from point1 to point2
    Vector3DType v2 = point3 - point1; // Vector from point1 to point3
    return crossProduct(v1, v2); // Cross product gives the normal
}

// Form the vector from two points
Vector3DType Vector3DType::formVector(const Vector3DType& point1, const Vector3DType& point2) {
    return point2 - point1; // Direction vector from point1 to point2
}

// Midpoint between two points
Vector3DType Vector3DType::midPoint(const Vector3DType& point1, const Vector3DType& point2) {
    return Vector3DType(
        (point1.getX() + point2.getX()) / 2.0f,
        (point1.getY() + point2.getY()) / 2.0f,
        (point1.getZ() + point2.getZ()) / 2.0f
    );
}

// Dot Product
float Vector3DType::dotProduct(const Vector3DType& point1, const Vector3DType& point2) {
    return (point1.getX() * point2.getX()) +
        (point1.getY() * point2.getY()) +
        (point1.getZ() * point2.getZ());
}

// Cross product
Vector3DType Vector3DType::crossProduct(const Vector3DType& point1, const Vector3DType& point2) {
    return Vector3DType(
        point1.getY() * point2.getZ() - point1.getZ() * point2.getY(),
        point1.getZ() * point2.getX() - point1.getX() * point2.getZ(),
        point1.getX() * point2.getY() - point1.getY() * point2.getX()
    );
}

// Check if lines are parallel
bool Vector3DType::areParallel_LineToLine(const Vector3DType& line1Start, const Vector3DType& line1End,
    const Vector3DType& line2Start, const Vector3DType& line2End) {
    Vector3DType direction1 = line1End - line1Start; // Direction vector of line 1
    Vector3DType direction2 = line2End - line2Start; // Direction vector of line 2

    // Check if the magnitude of the cross product is zero
    return crossProduct(direction1, direction2).magnitude() == 0.0f; // Directly using float
}

// Check if a line is parallel to a plane
//if parallel, direction vector of line should be perpendicular to normal of plane
bool Vector3DType::areParallel_LineToPlane(const Vector3DType& lineStart, const Vector3DType& lineEnd,
    const Vector3DType& planeNormal) {
    Vector3DType lineDirection = lineEnd - lineStart; // Direction vector of the line
    return dotProduct(lineDirection, planeNormal) == 0.0f; // Dot product should be zero
}

// Check if two planes are parallel
//if parallel, cross product should be 0
bool Vector3DType::areParallel_PlaneToPlane(const Vector3DType& planeNormal1, const Vector3DType& planeNormal2) {
    return crossProduct(planeNormal1, planeNormal2).magnitude() == 0.0f; // Check if the cross product is zero
}

// Check if lines are perpendicular
// if two lines are perpendicular dot product = 0
bool Vector3DType::arePerpendicular_LineToLine(const Vector3DType& line1Start, const Vector3DType& line1End,
    const Vector3DType& line2Start, const Vector3DType& line2End) {
    Vector3DType direction1 = line1End - line1Start; // Direction vector of line 1
    Vector3DType direction2 = line2End - line2Start; // Direction vector of line 2
    return dotProduct(direction1, direction2) == 0.0f; // Dot product should be zero
}


// Check if a line is perpendicular to a plane

bool Vector3DType::arePerpendicular_LineToPlane(const Vector3DType& lineStart, const Vector3DType& lineEnd,
    const Vector3DType& planeNormal) {
    Vector3DType lineDirection = lineEnd - lineStart; // Direction vector of the line

    // Check if the line is parallel to the plane
    if (dotProduct(lineDirection, planeNormal) == 0.0f) {
        return false; // The line is parallel to the plane
    }

    // Normalize the direction of the line and the normal of the plane
    Vector3DType normalizedLineDir = normalize(lineDirection);
    Vector3DType normalizedPlaneNormal = normalize(planeNormal);

    // Check if the line direction is perpendicular to the plane normal
    return (normalizedLineDir == normalizedPlaneNormal) || (normalizedLineDir == -normalizedPlaneNormal);
}

// Check if two planes are perpendicular
bool Vector3DType::arePerpendicular_PlaneToPlane(const Vector3DType& planeNormal1, const Vector3DType& planeNormal2) {
    return dotProduct(planeNormal1, planeNormal2) == 0.0f; // Dot product should be zero
}

////////////////// ANGLE //////////////////
// Calculate angle between 2 lines 
float Vector3DType::angle_BetweenLines(const Vector3DType& line1Start, const Vector3DType& line1End,
    const Vector3DType& line2Start, const Vector3DType& line2End) {
    // Form direction vectors for both lines
    Vector3DType direction1 = formVector(line1Start, line1End); // Vector from line1Start to line1End
    Vector3DType direction2 = formVector(line2Start, line2End); // Vector from line2Start to line2End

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

// Calculate angle between a line and a Plane in 3D
float Vector3DType::angle_BetweenLinePlane(const Vector3DType& lineStart, const Vector3DType& lineEnd,
    const Vector3DType& planeNormal) {
    // Calculate the direction vector of the line
    Vector3DType lineDirection = lineEnd - lineStart;

    // Calculate the dot product between the line direction and the plane normal
    float dotProd = dotProduct(lineDirection, planeNormal);

    // Calculate the magnitudes of the line direction and the plane normal
    float magnitudes = lineDirection.magnitude() * planeNormal.magnitude();

    // Check if either vector has zero magnitude to avoid division by zero
    if (magnitudes == 0.0f) {
        throw std::runtime_error("Magnitude of the line direction or plane normal is zero."); // Exception for zero magnitude
    }

    // Calculate the cosine of the angle between the line direction and the plane normal
    float cosTheta = dotProd / magnitudes;

    // Clamp the cosine value to the range [-1, 1] to prevent NaN from acos
    cosTheta = std::max(-1.0f, std::min(cosTheta, 1.0f));

    // The angle between the line and the plane is the complement of the angle between the line direction and the plane normal
    return M_PI_3D / 2 - std::acos(cosTheta); // Return the angle in radians; M_PI_3D/2 is 90 degrees
}

// Calculate the angle between two planes using their normal vectors
float Vector3DType::angle_BetweenPlanes(const Vector3DType& planeNormal1, const Vector3DType& planeNormal2) {
    // Calculate the dot product of the two plane normals
    float dotProd = dotProduct(planeNormal1, planeNormal2);

    // Calculate the magnitudes of the plane normals
    float magnitudes = planeNormal1.magnitude() * planeNormal2.magnitude();

    // Check if either plane normal has zero magnitude to avoid division by zero
    if (magnitudes == 0.0f) {
        throw std::runtime_error("Magnitude of one or both plane normals is zero."); // Exception for zero magnitude
    }

    // Calculate the cosine of the angle between the two normals
    float cosTheta = dotProd / magnitudes;

    // Clamp the cosine value to the range [-1, 1] to prevent NaN from acos
    cosTheta = std::max(-1.0f, std::min(cosTheta, 1.0f));

    // Calculate and return the angle between the two planes in radians
    return std::acos(cosTheta); // The angle between the two plane normals
}

// Conversion of angle from Radian to Degree
float Vector3DType::angle_RadtoDeg(const float angleRad) {
    return angleRad * (180 / M_PI_3D); // M_PI_3D is the constant for pi from math.h
}

// Conversion of angle from Degree to Radian
float Vector3DType::angle_DegtoRad(const float angleDeg) {
    return angleDeg * (M_PI_3D / 180);
}

////////////////// DISTANCE //////////////////
// Compute distance between two points in 3D
float Vector3DType::distance_PointToPoint(const Vector3DType& point1, const Vector3DType& point2) {
    return std::sqrt(
        std::pow(point2.getX() - point1.getX(), 2.0f) +
        std::pow(point2.getY() - point1.getY(), 2.0f) +
        std::pow(point2.getZ() - point1.getZ(), 2.0f)
    );
}

// Compute distance between a point and a line in 3D
float Vector3DType::distance_PointToLine(const Vector3DType& point, const Vector3DType& lineStart, const Vector3DType& lineEnd) {
    // Get the projected point of the point onto the line defined by lineStart and lineEnd
    Vector3DType projectedPoint = orthogonalProjection_PointToLine(point, lineStart, lineEnd);

    // Check if the projected point is within the line segment
    if ((projectedPoint.getX() >= std::min(lineStart.getX(), lineEnd.getX()) && projectedPoint.getX() <= std::max(lineStart.getX(), lineEnd.getX())) &&
        (projectedPoint.getY() >= std::min(lineStart.getY(), lineEnd.getY()) && projectedPoint.getY() <= std::max(lineStart.getY(), lineEnd.getY())) &&
        projectedPoint.getY() >= std::min(lineStart.getZ(), lineEnd.getZ()) && projectedPoint.getZ() <= std::max(lineStart.getZ(), lineEnd.getZ())) {
        return distance_PointToPoint(point, projectedPoint); // Return distance to the projected point
    }
    else {
        // If the projected point is outside the line segment, return the distance to the closest endpoint
        return std::min(distance_PointToPoint(point, lineStart), distance_PointToPoint(point, lineEnd));
    }
}

// Compute distance from a point to a plane in 3D
float Vector3DType::distance_PointToPlane(const Vector3DType& point, const Vector3DType& planePoint, const Vector3DType& planeNormal) {
    // Check if the plane normal is a zero vector
    if (planeNormal.magnitude() == 0.0f) {
        throw std::runtime_error("Plane normal vector is zero."); // Exception for zero normal
    }

    // Normalize the plane normal to ensure it has a length of 1
    Vector3DType normalizedPlaneNormal = normalize(planeNormal);

    // Calculate the vector from the plane point to the given point
    Vector3DType pointToPlane = point - planePoint; // Vector from the plane point to the point

    // Calculate thes distance from the point to the plane using the projection onto the normal
    // The absolute value ensures the distance is non-negative
    return std::abs(dotProduct(pointToPlane, normalizedPlaneNormal)); // Project the point onto the normalized normal
}

// Compute distance between two lines in 3D (returns 0 if they intersect)
float Vector3DType::distance_LineToLine(const Vector3DType& line1Start, const Vector3DType& line1End,
    const Vector3DType& line2Start, const Vector3DType& line2End) {
    // Check if either line segment is degenerate (i.e., start and end points are the same)
    if (line1Start == line1End) {
        return distance_PointToLine(line1Start, line2Start, line2End); // Distance from point to line segment
    }
    if (line2Start == line2End) {
        return distance_PointToLine(line2Start, line1Start, line1End); // Distance from point to line segment
    }

    // Calculate the minimum distance between the line segments by checking endpoints
    float dist1 = distance_PointToLine(line1Start, line2Start, line2End);
    float dist2 = distance_PointToLine(line1End, line2Start, line2End);
    float dist3 = distance_PointToLine(line2Start, line1Start, line1End);
    float dist4 = distance_PointToLine(line2End, line1Start, line1End);

    // Return the minimum distance
    return std::min({ dist1, dist2, dist3, dist4 });

}

// Compute distance from a line to a plane in 3D
float Vector3DType::distance_LineToPlane(const Vector3DType& lineStart, const Vector3DType& lineEnd,
    const Vector3DType& planePoint, const Vector3DType& planeNormal) {
    // Calculate the direction vector of the line
    Vector3DType lineDirection = lineEnd - lineStart;

    // Calculate the dot product of the line direction and the plane normal
    float dotProd = dotProduct(lineDirection, planeNormal);

    // Check if the line is parallel to the plane
    if (dotProd == 0.0f) {
        throw std::runtime_error("The line is parallel to the plane."); // Exception for parallel lines
    }

    // Calculate the vector from the line start to the plane point
    Vector3DType pointToPlane = planePoint - lineStart;

    // Calculate and return the distance from the line to the plane
    return std::abs(dotProduct(pointToPlane, planeNormal)) / planeNormal.magnitude();  // Distance formula
}

// Compute distance between two planes in 3D (returns 0 if they are coincident)
float Vector3DType::distance_PlaneToPlane(const Vector3DType& planePoint1, const Vector3DType& planeNormal1,
    const Vector3DType& planePoint2, const Vector3DType& planeNormal2) {
    // Check if the planes are parallel by examining the cross product of their normal vectors
    if (crossProduct(planeNormal1, planeNormal2).magnitude() != 0.0f) {
        throw std::runtime_error("Planes are not parallel."); // Exception if planes are not parallel
    }

    // Calculate the vector from a point on the first plane to a point on the second plane
    Vector3DType pointDiff = planePoint2 - planePoint1;

    // Calculate the distance between the two parallel planes
    return std::abs(dotProduct(pointDiff, planeNormal1)) / planeNormal1.magnitude();  // Distance formula
}

////////////////// ORTHOGONAL PROJECTIONS //////////////////
//Orthogonal Projection of a Point onto a Line
//Projects a given point onto a specified line using vector projection.
Vector3DType Vector3DType::orthogonalProjection_PointToLine(const Vector3DType& point,
    const Vector3DType& lineStart,
    const Vector3DType& lineEnd) {
    // Calculate the direction vector of the line segment
    Vector3DType lineDirection = formVector(lineStart, lineEnd); // Direction vector of the line

    // Check if the line direction is a zero vector (degenerate line case)
    if (lineDirection.magnitude() == 0.0f) {
        throw std::runtime_error("Line start and end points are the same."); // Exception for degenerate line
    }

    // Calculate the vector from the start of the line to the given point
    Vector3DType pointToStart = formVector(lineStart, point); // Vector from line start to point

    // Calculate the projection factor using the dot product
    float t = dotProduct(pointToStart, lineDirection) / dotProduct(lineDirection, lineDirection); // Projection factor

    // Calculate and return the projected point on the line
    return lineStart + (lineDirection * t); // Projected point on the line
}

//Orthogonal Projection of a Point onto a Plane
//Projects a point onto a plane defined by a normal and a point on the plane
Vector3DType Vector3DType::orthogonalProjection_PointToPlane(const Vector3DType& point,
    const Vector3DType& planeNormal,
    const Vector3DType& planePoint) {
    // Check if the plane normal is a zero vector
    if (planeNormal.magnitude() == 0.0f) {
        throw std::runtime_error("Plane normal vector is zero."); // Exception for zero normal
    }

    // Calculate the vector from a point on the plane to the given point
    Vector3DType pointToPlane = formVector(planePoint, point); // Vector from plane point to the point

    // Normalize the plane normal vector
    Vector3DType normalizedPlaneNormal = normalize(planeNormal);

    // Calculate the distance from the point to the plane
    float distance = dotProduct(pointToPlane, normalizedPlaneNormal); // Distance from point to plane

    // Calculate and return the projected point on the plane
    return point - (normalizedPlaneNormal * distance); // Projected point on the plane
}



////////////////// REFLECTIONS //////////////////
//Reflection of a Point about a Line
//Projects a point onto a line and calculates the reflection point
Vector3DType Vector3DType::reflection_PointToLine(const Vector3DType& point,
    const Vector3DType& lineStart,
    const Vector3DType& lineEnd) {
    // Calculate the direction vector of the line segment
    Vector3DType lineDirection = formVector(lineStart, lineEnd); // Direction of the line

    // Check if the line direction is a zero vector (degenerate line case)
    if (lineDirection.magnitude() == 0.0f) {
        throw std::runtime_error("Line start and end points are the same."); // Exception for degenerate line
    }

    // Normalize the line direction
    Vector3DType normalizedLineDirection = normalize(lineDirection); // Normalize the direction vector

    // Calculate the vector from the start of the line to the given point
    Vector3DType pointToStart = formVector(lineStart, point); // Vector from line start to point

    // Calculate the projection factor using the dot product
    float t = dotProduct(pointToStart, normalizedLineDirection) / dotProduct(normalizedLineDirection, normalizedLineDirection);

    // Calculate the projected point on the line
    Vector3DType projection = lineStart + (normalizedLineDirection * t); // Projected point on the line

    // Calculate and return the reflection point
    // The reflection point is double the distance from the projection to the original point
    return projection + (projection - point); // Reflection point about the line
}


//Reflection of a Point about a Plane
//Computes the reflection of a point across a defined plane using the plane normal
Vector3DType Vector3DType::reflection_PointToPlane(const Vector3DType& point,
    const Vector3DType& planeNormal,
    const Vector3DType& planePoint) {
    // Check if the plane normal is a zero vector
    if (planeNormal.magnitude() == 0.0f) {
        throw std::runtime_error("Plane normal vector is zero."); // Exception for zero normal
    }

    // Calculate the vector from the plane point to the given point
    Vector3DType pointToPlane = formVector(planePoint, point); // Vector from plane point to the point

    // Calculate the distance from the point to the plane
    float distance = dotProduct(pointToPlane, planeNormal) / planeNormal.magnitude(); // Distance from point to plane

    // Calculate and return the reflection point across the plane
    return point - (planeNormal * (2 * distance)); // Reflection point
}

// Utility function to test the vector
std::string Vector3DType::vector3dTestCases() {
    std::string VectorCases = "";
    std::cout << "\n---- Testing Cases for Vector3D ----\n";
    VectorCases += "\n---- Testing Cases for Vector3D ----\n";
    // Test Vector3DType constructor
    Vector3DType v1(3.0f, 4.0f, 5.0f);
    Vector3DType v2(1.0f, 2.0f, 3.0f);
    Vector3DType v3(0.0f, 0.0f, 0.0f);
    Vector3DType v4(0.0f, 1.0f, 0.0f); // Used for normal calculations

    // Test Addition
    Vector3DType sum = v1 + v2;
    std::cout << "v1 + v2 = (" << sum.getX() << ", " << sum.getY() << ", " << sum.getZ() << ")\n"; // Expected: (4.0, 6.0, 8.0)

    // Test Subtraction
    Vector3DType diff = v1 - v2;
    std::cout << "v1 - v2 = (" << diff.getX() << ", " << diff.getY() << ", " << diff.getZ() << ")\n"; // Expected: (2.0, 2.0, 2.0)

    // Test Unary Negation
    Vector3DType neg = -v1;
    std::cout << "-v1 = (" << neg.getX() << ", " << neg.getY() << ", " << neg.getZ() << ")\n"; // Expected: (-3.0, -4.0, -5.0)

    // Test Scalar Multiplication
    Vector3DType scaled = v1 * 2.0f;
    std::cout << "v1 * 2 = (" << scaled.getX() << ", " << scaled.getY() << ", " << scaled.getZ() << ")\n"; // Expected: (6.0, 8.0, 10.0)

    // Test Scalar Division
    Vector3DType divided = v1 / 2.0f;
    std::cout << "v1 / 2 = (" << divided.getX() << ", " << divided.getY() << ", " << divided.getZ() << ")\n"; // Expected: (1.5, 2.0, 2.5)

    // Test Equality
    bool isEqual = (v1 == v2);
    std::cout << "v1 == v2: " << (isEqual ? "true" : "false") << "\n"; // Expected: false

    // Test Inequality
    bool isNotEqual = (v1 != v2);
    std::cout << "v1 != v2: " << (isNotEqual ? "true" : "false") << "\n"; // Expected: true

    // Test Magnitude
    float mag = v1.magnitude();
    std::cout << "Magnitude of v1: " << mag << "\n"; // Expected: 7.07107

    // Test Normalization
    try {
        Vector3DType normalized = v1.normalize(v1);
        std::cout << "Normalized v1: (" << normalized.getX() << ", " << normalized.getY() << ", " << normalized.getZ() << ")\n"; // Expected: (0.424264, 0.565685, 0.707107)
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Error: " << e.what() << "\n";
    }

    // Test Normal Vector for Plane
    Vector3DType normal = Vector3DType::normalVector_Plane(v1, v2, v3);
    std::cout << "Normal vector of the plane: (" << normal.getX() << ", " << normal.getY() << ", " << normal.getZ() << ")\n"; // Expected: (2.0, -4.0, 2.0)

    // Test Midpoint
    Vector3DType midpoint = Vector3DType::midPoint(v1, v2);
    std::cout << "Midpoint between v1 and v2: (" << midpoint.getX() << ", " << midpoint.getY() << ", " << midpoint.getZ() << ")\n"; // Expected: (2.0, 3.0, 4.0)

    // Test Dot Product
    float dotProd = Vector3DType::dotProduct(v1, v2);
    std::cout << "Dot product of v1 and v2: " << dotProd << "\n"; // Expected: 26.0

    // Test Cross Product
    Vector3DType crossProd = Vector3DType::crossProduct(v1, v2);
    std::cout << "Cross product of v1 and v2: (" << crossProd.getX() << ", " << crossProd.getY() << ", " << crossProd.getZ() << ")\n"; // Expected: (2.0, -4.0, 2.0)

    // Test Distance Point to Point
    float distancePP = Vector3DType::distance_PointToPoint(v1, v2);
    std::cout << "Distance between v1 and v2: " << distancePP << "\n"; // Expected: 3.4641

    // Test Distance Point to Line
    float distancePL = Vector3DType::distance_PointToLine(v1, Vector3DType(5.0f, 2.0f, 8.0f), Vector3DType(1.0f, 1.0f, 1.0f));
    std::cout << "Distance from v1 to line: " << distancePL << "\n"; // Expected: 2.44019

    // Test Distance Point to Plane
    float distancePP2 = Vector3DType::distance_PointToPlane(v1, Vector3DType(0.0f, 0.0f, 0.0f), Vector3DType(0.0f, 0.0f, 1.0f));
    std::cout << "Distance from v1 to plane: " << distancePP2 << "\n"; // Expected: 5.0

    // Test Angle Between Lines
    float angleBetweenLines = Vector3DType::angle_BetweenLines(Vector3DType(0.0f, 0.0f, 0.0f), v1,
        Vector3DType(0.0f, 0.0f, 0.0f), v2);
    std::cout << "Angle between lines: " << angleBetweenLines << " radians\n"; // Expected: 0.186239 radians

    // Test Reflection Point to Line
    Vector3DType reflectionLine = Vector3DType::reflection_PointToLine(v1, Vector3DType(0.0f, 0.0f, 0.0f), v2);
    std::cout << "Reflection of v1 about line: (" << reflectionLine.getX() << ", " << reflectionLine.getY() << ", " << reflectionLine.getZ() << ")\n"; // Expected: (0.7142, 3.4286, 6.1428)

    // Test Reflection Point to Plane
    Vector3DType reflectionPlane = Vector3DType::reflection_PointToPlane(v1, Vector3DType(0.0f, 0.0f, 1.0f), Vector3DType(0.0f, 0.0f, 0.0f));
    std::cout << "Reflection of v1 about plane: (" << reflectionPlane.getX() << ", " << reflectionPlane.getY() << ", " << reflectionPlane.getZ() << ")\n"; // Expected: (3.0, 4.0, -5.0)

    // Test Orthogonal Projection of a Point onto a Line
    Vector3DType projectionLine = Vector3DType::orthogonalProjection_PointToLine(v1, Vector3DType(3.0f, 7.0f, 2.0f), Vector3DType(1.0f, 1.0f, 1.0f));
    std::cout << "Orthogonal projection of v1 onto line: (" << projectionLine.getX() << ", " << projectionLine.getY() << ", " << projectionLine.getZ() << ")\n"; // Expected:(2.26829, 4.80488, 1.63415)

    // Test Orthogonal Projection of a Point onto a Plane
    Vector3DType projectionPlane = Vector3DType::orthogonalProjection_PointToPlane(v1, Vector3DType(4.0f, 1.0f, 5.0f), Vector3DType(0.0f, 0.0f, 0.0f));
    std::cout << "Orthogonal projection of v1 onto plane: (" << projectionPlane.getX() << ", " << projectionPlane.getY() << ", " << projectionPlane.getZ() << ")\n"; // Expected: (-0.904762, 3.02381, 0.119048)

    // Test Distance between Two Lines
    float distanceLL = Vector3DType::distance_LineToLine(Vector3DType(3.0f, 3.0f, 7.0f), Vector3DType(4.0f, 4.0f, 3.0f),
        Vector3DType(1.0f, 5.0f, 1.0f), Vector3DType(7.0f, 6.0f, 9.0f));
    std::cout << "Distance between two lines: " << distanceLL << "\n"; // Expected: 1.79383

    // Test Distance from a Line to a Plane
    float distanceLP = Vector3DType::distance_LineToPlane(Vector3DType(5.0f, 1.0f, 2.0f), Vector3DType(1.0f, 1.0f, 1.0f),
        Vector3DType(2.0f, 5.0f, 5.0f), Vector3DType(7.0f, 0.0f, 1.0f));
    std::cout << "Distance from line to plane: " << distanceLP << "\n"; // Expected: 2.54558

    // Test Distance between Two Planes
    float distancePP3 = Vector3DType::distance_PlaneToPlane(Vector3DType(0.0f, 0.0f, 0.0f), Vector3DType(0.0f, 0.0f, 1.0f),
        Vector3DType(0.0f, 0.0f, 5.0f), Vector3DType(0.0f, 0.0f, 1.0f));
    std::cout << "Distance between two planes: " << distancePP3 << "\n"; // Expected: 5.0

    // Test Angle Between Two Planes
    Vector3DType planeNormal1(0.0f, 0.0f, 1.0f); // Normal for first plane
    Vector3DType planeNormal2(1.0f, 0.0f, 0.0f); // Normal for second plane
    float angleBetweenPlanes = Vector3DType::angle_BetweenPlanes(planeNormal1, planeNormal2);
    std::cout << "Angle between planes: " << angleBetweenPlanes << " radians\n"; // Expected: 90 degrees (π/2 radians)
    std::cout << "\n---- End of testing for Vector3D ----\n\n";
    return VectorCases;
}




