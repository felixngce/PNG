#pragma once
#ifndef Vector2D_H
#define Vector2D_H




constexpr float M_PI = 3.14159265358979323846f;

class Vector2DType {

private:
    float x, y;


public:

    struct ReflectedLineSegment {
        Vector2DType* start;
        Vector2DType* end;

    };

    // Constructor
    Vector2DType(float x = 0.0f, float y = 0.0f);


    ////////////////// OPERATORS //////////////////
    // Addition
    Vector2DType operator+(const Vector2DType& v) const;

    // Subtraction
    Vector2DType operator-(const Vector2DType& v) const;

    // Scalar Multiplication
    Vector2DType operator*(float scalar) const;

    // Scalar Division
    Vector2DType operator/(float scalar) const;



    ////////////////// CALCULATIONS //////////////////

    // Magnitude (also known as the length of the vector)
    float magnitude() const;

    // Normalize the vector (Standard Unit Vector)
    Vector2DType normalize() const;

    // Computing the normal of the vector
    Vector2DType normalVector() const;

    // Form the vector
    Vector2DType formVector(const Vector2DType& point1, const Vector2DType& point2) const;

    // Dot Product
    Vector2DType midPoint(const Vector2DType& lineStart, const Vector2DType& lineEnd) const;

    // Dot Product
    float dotProduct(const Vector2DType& point1, const Vector2DType& point2) const;

    // Gradient
    float gradientOfLine(const Vector2DType& point1, const Vector2DType& point2) const;

    // Check if lines are parallel
    bool areParallel(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const;

    // Check if lines are perpendicular
    bool arePerpendicular(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const;




    ////////////////// ANGLE //////////////////
    // Calculate angle using Sine (3D)
    float angle_3D(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const;

    // Calculate angle using Cosine
    float angle_2D(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const;

    // Calculate angle between 2 lines 
    float angle_BetweenLines(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const;

    // Conversion of angle from Rad to Degreee
    float angle_RadtoDeg(const float angleRad) const;

    // Cnversion of angle from Degree to Radian
    float angle_DegtoRad(const float angleRad) const;



    ////////////////// DISTANCE //////////////////
    // Compute distance between two point
    float distance_PointToPoint(const Vector2DType& point1, const Vector2DType& point2) const;

    // Compute distance between point and line
    float distance_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd) const;

    // Compute distance between two lines (returns 0 if they intersect)
    float distance_LineToLine(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const;



    ////////////////// ORTHOGORNAL PROJECTIONS //////////////////
    // Orthogonal project of point to line
    Vector2DType orthogonalProjection_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd) const;

    // Orthogonal project of line segment about another line segment
    Vector2DType orthogonalProjection_LineToLine(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const;



    ////////////////// REFLECTIONS //////////////////
     // Orthogonal reflection of point to line
    Vector2DType reflection_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd) const;

    // Reflection of a line segment about another line segment
    //ReflectedLineSegment reflection_Lines(const Vector2DType& lineStart, const Vector2DType& lineEnd, 
    //                                       const Vector2DType& lineSegmentStart, const Vector2DType& lineSegmentEnd) const;
    // Skew reflection of point to line
    Vector2DType skewReflection_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd) const;

    // Skew reflection of a line segment about another line segment
    //ReflectedLineSegment Vector2DType::skewReflection_LineToLine(const Vector2DType& lineStart, const Vector2DType& lineEnd, 
    //                                                            const Vector2DType& axisLineStart, const Vector2DType& axisLineEnd) const

};

using Vec2 = float;

#endif // Vector2DType_H