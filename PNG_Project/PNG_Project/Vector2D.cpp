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
    return Vector2DType(x + v.x, y + v.y);
}

// Subtraction operator
Vector2DType Vector2DType::operator-(const Vector2DType& v) const {
    return Vector2DType(x - v.x, y - v.y);
}


// Scalar Multiplication
Vector2DType Vector2DType::operator*(float scalar) const {
    return Vector2DType(x * scalar, y * scalar);
}

//Division Multiplication
Vector2DType Vector2DType::operator/(float scalar) const {
    if (scalar == 0) {
        throw std::runtime_error("Division by zero is not allowed.");
    }
    return Vector2DType(x / scalar, y / scalar);
}

//Equal Equal Boolean
bool Vector2DType::operator==(const Vector2DType& other) const {
    return x == other.x && y == other.y;
}

//Not Equal Boolean
bool Vector2DType::operator!=(const Vector2DType& other) const {
    return !(*this == other);
}



//////////////// CALCULATIONS //////////////////
// Magnitude (length of the vector)
float Vector2DType::magnitude() const {
    // Use getX() and getY() to access x and y
    return std::sqrt(x * x + y * y);
}

// Normalize the vector (unit vector)
Vector2DType Vector2DType::normalize(const Vector2DType& v) {
    float mag = v.magnitude();
    if (mag == 0) {
        throw std::runtime_error("Cannot normalize a zero vector");
    }
    // Use getX() and getY() to access x and y
    return Vector2DType(v.x / mag, v.y / mag);
}

// Normal vector (perpendicular vector)
// direction vector = (x,y)
// normal vector = (-y,x)
Vector2DType Vector2DType::normalVector() const {
    // Use getX() and getY() to access x and y
    return Vector2DType(-y, x); // Rotates the vector by 90 degrees
}

// Form the vector from two points
Vector2DType Vector2DType::formVector(const Vector2DType& lineStart, const Vector2DType& lineEnd) {
    // Use operator- that already handles x and y with getter methods
    return lineEnd - lineStart;
}

// Find the midpoint of the vector
Vector2DType Vector2DType::midPoint(const Vector2DType& lineStart, const Vector2DType& lineEnd) {
    // Use getX() and getY() to access x and y
    return Vector2DType((lineStart.x + lineEnd.x) / 2,
        (lineStart.y + lineEnd.y) / 2);
}

// Dot Product of two vectors
float Vector2DType::dotProduct(const Vector2DType& lineStart, const Vector2DType& lineEnd) {
    // Use getX() and getY() to access x and y
    return (lineStart.x * lineEnd.x) + (lineStart.y * lineEnd.y);
}

// Gradient of the line 
float Vector2DType::gradientOfLine(const Vector2DType& point1, const Vector2DType& point2) {
    // Use getX() and getY() to access x and y
    if (point2.x == point1.x) {
        throw std::runtime_error("Line is vertical, no gradient.");
    }

    if (point2.y == point1.y) {
        std::cout << "Line is horizontal, gradient = 0." << std::endl;
        return 0.0f; // Explicitly return 0 for a horizontal line
    }

    // Calculate the gradient
    return (point2.y - point1.y) / (point2.x - point1.x);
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
    return angleRad * (180.0f / M_PI); // Convert radians to degrees
}

// Convert angle from Degrees to Radians
float Vector2DType::angle_DegtoRad(const float angleDeg) {
    return angleDeg * (M_PI / 180.0f); // Convert degrees to radians
}



////////////////// DISTANCE //////////////////
// Compute distance between two points
float Vector2DType::distance_PointToPoint(const Vector2DType& point1, const Vector2DType& point2) {
    return std::sqrt(
        std::pow(point2.x - point1.x, 2.0f) +
        std::pow(point2.y - point1.y, 2.0f)
    );
}

// Compute distance from a point to a line segment
float Vector2DType::distance_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd) {
    // Get the projected point of the point onto the line defined by lineStart and lineEnd
    Vector2DType projectedPoint = orthogonalProjection_PointToLine(point, lineStart, lineEnd);

    // Check if the projected point is within the line segment
    if ((projectedPoint.x >= std::min(lineStart.x, lineEnd.x) && projectedPoint.x <= std::max(lineStart.x, lineEnd.x)) &&
        (projectedPoint.y >= std::min(lineStart.y, lineEnd.y) && projectedPoint.y <= std::max(lineStart.y, lineEnd.y))) {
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
    float reflectedX = point.x + 2 * (projection.x - point.x);
    float reflectedY = point.y + 2 * (projection.y - point.y);

    // Return the reflected point as a new Vector2DType object
    return Vector2DType(reflectedX, reflectedY);
}
