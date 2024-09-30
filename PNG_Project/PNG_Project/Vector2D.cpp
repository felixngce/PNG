#include "Vector2D.h"
#include <math.h>
#include <iostream>

/// Constructor definition

Vector2DType::Vector2DType(float x, float y) : x(x), y(y) {}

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

// Scalar Division

Vector2DType Vector2DType::operator/(float scalar) const {
    if (scalar == 0) {
        throw std::runtime_error("Math Error, division by zero.");
    }
    return Vector2DType(x / scalar, y / scalar);
}



//////////////// CALCULATIONS //////////////////

// Magnitude (length of the vector)

float Vector2DType::magnitude() const {
    return std::sqrt(x * x + y * y);
}

// Normalize the vector (unit vector)

Vector2DType Vector2DType::normalize() const {
    float mag = magnitude();
    if (mag == 0) {
        throw std::runtime_error("Cannot normalize a zero vector");
    } 
    return Vector2DType(x / mag, y / mag);
}

// Normal vector (perpendicular vector)
// direction vector = (x,y)
// normal vector = (-y,x)

Vector2DType Vector2DType::normalVector() const {
    return Vector2DType(-y, x); // 90-degree clockwise rotation
}

// Form the vector from two points

Vector2DType Vector2DType::formVector(const Vector2DType& lineStart, const Vector2DType& lineEnd) const {
    Vector2DType vector = lineEnd - lineStart;
    return vector;
}

// Find the midpoint of the vector

Vector2DType Vector2DType::midPoint(const Vector2DType& lineStart, const Vector2DType& lineEnd) const {
    return Vector2DType((lineStart.x + lineEnd.x) / 2, (lineStart.y + lineEnd.y) / 2);
}

// Dot Product of two vectors

float Vector2DType::dotProduct(const Vector2DType& lineStart, const Vector2DType& lineEnd) const {
    return (lineStart.x * lineEnd.x) + (lineStart.y * lineEnd.y);
}

// Gradient of the line 

float Vector2DType::gradientOfLine(const Vector2DType& point1, const Vector2DType& point2) const {
    if (point2.x == point1.x) {
        throw std::runtime_error("Line is Verticle, no gradient.");
    }

    if (point2.y == point1.y) {
        std::cout << "Line is Horizontal, gradient = 0.";
    }
    return (point2.y - point1.y) / (point2.x - point1.x);
}

// Check if lines are parallel

bool Vector2DType::areParallel(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const {
    // Calculate direction vectors for the lines
    Vector2DType direction1 = formVector(line1Start,line1End);
    Vector2DType direction2 = formVector(line2Start,line2End);

    // Check for zero-length direction vector
    if (direction1.magnitude() == 0 || direction2.magnitude() == 0) {
        throw std::runtime_error("Either line is a point, they cannot be parallel.");
    }

    // Compare the slopes: dy1/dx1 == dy2/dx2 can be rewritten using dot product
    // If direction1 is a scalar multiple of direction2, they are parallel.
    // This can be determined by checking the cross product == 0.
    return (direction1.x * direction2.y == direction1.y * direction2.x);
}

// Check if lines are perpendicular

bool Vector2DType::arePerpendicular(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const {
    // Calculate direction vectors for the lines
    Vector2DType direction1 = formVector(line1Start,line1End); // (dx1, dy1)
    Vector2DType direction2 = formVector(line2Start,line2End); // (dx2, dy2)

    // Check if either line is a point (zero-length vector)
    if (direction1.magnitude() == 0 || direction2.magnitude() == 0) {
        
        throw std::runtime_error("Either line is a point, they cannot be perpendicular.");
    }

    // Use the dot product to check for perpendicularity
    return dotProduct(direction1, direction2) == 0;
}



////////////////// ANGLE //////////////////
// Angle using Sine

float Vector2DType::angle_3D(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const {
    Vector2DType direction1 = formVector(line1Start, line1End); // (dx1, dy1)
    Vector2DType direction2 = formVector(line2Start, line2End); // (dx2, dy2)

    // Cross product magnitude (2D z-component)
    float sinTheta = (direction1.x * direction2.y - direction1.y * direction2.x) /
                 (direction1.magnitude() * direction2.magnitude());

    return asin(sinTheta); // returns angle in radians, using math.h's asin
}

// Angle using Cosine

float Vector2DType::angle_2D(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const {
    Vector2DType direction1 = formVector(line1Start,line1End); // (dx1, dy1)
    Vector2DType direction2 = formVector(line2Start,line2End); // (dx2, dy2)

    float cosTheta = dotProduct(direction1, direction2) / (direction1.magnitude() * direction2.magnitude());
    return std::acos(cosTheta); // returns angle in radians
}

// Angle between two lines

float Vector2DType::angle_BetweenLines(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const {
    Vector2DType direction1 = formVector(line1Start,line1End); // (dx1, dy1)
    Vector2DType direction2 = formVector(line2Start,line2End); // (dx2, dy2)

    float cosTheta = dotProduct(direction1, direction2) / (direction1.magnitude() * direction2.magnitude());
    return std::acos(cosTheta); // Returns angle in radians
}

// Convert angle from Radians to Degrees

float Vector2DType::angle_RadtoDeg(const float angleRad) const {
    return angleRad * (180.0 / M_PI); // Convert radians to degrees
}

// Convert angle from Degrees to Radians

float Vector2DType::angle_DegtoRad(const float angleDeg) const {
    return angleDeg * (M_PI / 180.0); // Convert degrees to radians
}



////////////////// DISTANCE //////////////////
// Compute distance between two points

float Vector2DType::distance_PointToPoint(const Vector2DType& point1, const Vector2DType& point2) const {
    return std::sqrt(std::pow(point2.x - point1.x, 2) + std::pow(point2.y - point1.y, 2));
}

// Compute distance from a point to a line segment

float Vector2DType::distance_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd) const {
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
                                   const Vector2DType& line2Start, const Vector2DType& line2End) const {
    // Check if the two line segments intersect
    if (doLinesIntersect(line1Start, line1End, line2Start, line2End)) {
        return 0.0f;  // If they intersect, the distance is zero
    }
    
    // Calculate the minimum distance between the line segments by checking endpoints
    float dist1 = distance_PointToLine(line1Start, line2Start, line2End);
    float dist2 = distance_PointToLine(line1End, line2Start, line2End);
    float dist3 = distance_PointToLine(line2Start, line1Start, line1End);
    float dist4 = distance_PointToLine(line2End, line1Start, line1End);
    
    // Return the minimum distance
    return std::min({dist1, dist2, dist3, dist4});
}



////////////////// ORTHOGONAL PROJECTIONS //////////////////
// Orthogonal project a point onto a line segment

Vector2DType Vector2DType::orthogonalProjection_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd) const {
    Vector2DType lineVector = formVector(lineStart, lineEnd); // Direction vector of the line
    Vector2DType pointVector = formVector(lineStart, point); // Vector from line start to the point

    float lineLengthSquared = dotProduct(lineVector, lineVector);
    if (lineLengthSquared == 0){
        throw std::runtime_error("Line is a point, no orthogonal projection.");
    } 

    float t = dotProduct(pointVector, lineVector) / lineLengthSquared; // Projection factor
    if (t < 0 || t > 1) {
        throw std::runtime_error("Projection falls outside the line segment.");
    }
    return lineStart + lineVector * t; // Return the projected point on the line
}

// Orthogonal project a line segment onto another line segment

Vector2DType Vector2DType::orthogonalProjection_LineToLine(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const {
    Vector2DType projection1 = orthogonalProjection_PointToLine(line1Start, line2Start, line2End);
    Vector2DType projection2 = orthogonalProjection_PointToLine(line1End, line2Start, line2End);
    
    // Determine the midpoint of the two projections as a way to represent the projection of the line segment
    return midPoint(projection1, projection2);
}

////////////////// REFLECTIONS //////////////////

Vector2DType Vector2DType::reflection_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd) const {
    // Compute the orthogonal projection of the point onto the line
    Vector2DType projection = orthogonalProjection_PointToLine(point, lineStart, lineEnd);

    // Calculate the reflected point
    Vector2DType reflectedPoint = Vector2DType(
        point.x + 2 * (projection.x - point.x),
        point.y + 2 * (projection.y - point.y)
    );

    return reflectedPoint;
}

//
/*typename Vector2DType::ReflectedLineSegment Vector2DType::reflection_Lines(
    const Vector2DType& lineStart,
    const Vector2DType& lineEnd,
    const Vector2DType& lineSegmentStart,
    const Vector2DType& lineSegmentEnd) const {

    ReflectedLineSegment reflected;

    // Reflect the start point of the line segment
    Vector2DType projectionStart = orthogonalProjection_PointToLine(lineSegmentStart, lineStart, lineEnd);
    reflected.start = Vector2DType(
        lineSegmentStart.x + 2 * (projectionStart.x - lineSegmentStart.x),
        lineSegmentStart.y + 2 * (projectionStart.y - lineSegmentStart.y)
    );

    // Reflect the end point of the line segment
    Vector2DType projectionEnd = orthogonalProjection_PointToLine(lineSegmentEnd, lineStart, lineEnd);
    reflected.end = Vector2DType(
        lineSegmentEnd.x + 2 * (projectionEnd.x - lineSegmentEnd.x),
        lineSegmentEnd.y + 2 * (projectionEnd.y - lineSegmentEnd.y)
    );

    return reflected; // Return the reflected line segment
}*/


Vector2DType Vector2DType::skewReflection_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd) const {
    // Compute the projection of the point onto the line
    Vector2DType projection = orthogonalProjection_PointToLine(point, lineStart, lineEnd);
    
    // Calculate the reflection using the projection point
    Vector2DType reflectedPoint = point + (projection - point) * 2.0f;
    
    return reflectedPoint;
}

//
/*typename Vector2DType::ReflectedLineSegment Vector2DType::skewReflection_LineToLine(const Vector2DType& lineStart, const Vector2DType& lineEnd, 
                                                                                  const Vector2DType& lineSegmentStart, const Vector2DType& lineSegmentEnd) const {
    ReflectedLineSegment reflected;
    
    // Reflect the start point of the line
    Vector2DType reflectedStart = skewReflection_PointToLine(lineStart, lineSegmentStart, lineSegmentEnd);
    
    // Reflect the end point of the line
    Vector2DType reflectedEnd = skewReflection_PointToLine(lineEnd, lineSegmentStart, lineSegmentEnd);

    // Store the reflected points in the ReflectedLineSegment structure
    reflected.start = reflectedStart;
    reflected.end = reflectedEnd;
    
    return reflected;
}*/