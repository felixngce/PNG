#pragma once
#ifndef Vector2D_H
#define Vector2D_H

#include <math.h>


template<typename T>
class Vector2DType {
private:
    T x, y;

public:

    struct ReflectedLineSegment {
        Vector2D<T> start;
        Vector2D<T> end;

    };

    struct ReflectedLineSegment {
        Vector2D<T> start;
        Vector2D<T> end;

    };

    // Constructor
    Vector2D(T x = T(0), T y = T(0));


    ////////////////// OPERATORS //////////////////
        // Addition
    Vector2D operator+(const Vector2D& v) const;

    // Subtraction
    Vector2D operator-(const Vector2D& v) const;

    // Scalar Multiplication
    Vector2D operator*(T scalar) const;

    // Scalar Division
    Vector2D operator/(T scalar) const;



    ////////////////// CALCULATIONS //////////////////

        // Magnitude (also known as the length of the vector)
    T magnitude() const;

    // Normalize the vector (Standard Unit Vector)
    Vector2D normalize() const;

    // Computing the normal of the vector
    Vector2D normalVector() const;

    // Form the vector
    Vector2D formVector(const Vector2D& point1, const Vector2D& point2) const;

    // Dot Product
    Vector2D<T> midPoint(const Vector2D& lineStart, const Vector2D& lineEnd) const;

    // Dot Product
    T dotProduct(const Vector2D& point1, const Vector2D& point2) const;

    // Gradient
    T gradientOfLine(const Vector2D& point1, const Vector2D& point2) const;

    // Check if lines are parallel
    bool areParallel(const Vector2D& line1Start, const Vector2D& line1End, const Vector2D& line2Start, const Vector2D& line2End) const;

    // Check if lines are perpendicular
    bool arePerpendicular(const Vector2D& line1Start, const Vector2D& line1End, const Vector2D& line2Start, const Vector2D& line2End) const;




    ////////////////// ANGLE //////////////////
        // Calculate angle using Sine (3D)
    T angle_3D(const Vector2D& line1Start, const Vector2D& line1End, const Vector2D& line2Start, const Vector2D& line2End) const;

    // Calculate angle using Cosine
    T angle_2D(const Vector2D& line1Start, const Vector2D& line1End, const Vector2D& line2Start, const Vector2D& line2End) const;

    // Calculate angle between 2 lines 
    T angle_BetweenLines(const Vector2D& line1Start, const Vector2D& line1End, const Vector2D& line2Start, const Vector2D& line2End) const;

    // Conversion of angle from Rad to Degreee
    T angle_RadtoDeg(const T angleRad) const;

    // Cnversion of angle from Degree to Radian
    T angle_DegtoRad(const T angleRad) const;


    ////////////////// DISTANCE //////////////////
        // Compute distance between two point
    T distance_PointToPoint(const Vector2D& point1, const Vector2D& point2) const;

    // Compute distance between point and line
    T distance_PointToLine(const Vector2D& point, const Vector2D& lineStart, const Vector2D& lineEnd) const;

    // Compute distance between two lines (returns 0 if they intersect)
    T distance_LineToLine(const Vector2D& line1Start, const Vector2D& line1End, const Vector2D& line2Start, const Vector2D& line2End) const;


    ////////////////// ORTHOGORNAL PROJECTIONS //////////////////
        // Orthogonal project of point to line
    Vector2D orthogonalProjection_PointToLine(const Vector2D& point, const Vector2D& lineStart, const Vector2D& lineEnd) const;

    // Orthogonal project of line segment about another line segment
    Vector2D orthogonalProjection_LineToLine(const Vector2D& line1Start, const Vector2D& line1End, const Vector2D& line2Start, const Vector2D& line2End) const;



    ////////////////// REFLECTIONS //////////////////

        // Orthogonal reflection of point to line
    Vector2D reflection_PointToLine(const Vector2D& point, const Vector2D& lineStart, const Vector2D& lineEnd) const;

    // Reflection of a line segment about another line segment
    //ReflectedLineSegment reflection_Lines(const Vector2D& lineStart, const Vector2D& lineEnd, 
   //                                       const Vector2D& lineSegmentStart, const Vector2D& lineSegmentEnd) const;
    // Skew reflection of point to line
    Vector2D skewReflection_PointToLine(const Vector2D& point, const Vector2D& lineStart, const Vector2D& lineEnd) const;

    // Skew reflection of a line segment about another line segment
    //ReflectedLineSegment Vector2D<T>::skewReflection_LineToLine(const Vector2D& lineStart, const Vector2D& lineEnd, 
    //                                                            const Vector2D& axisLineStart, const Vector2D& axisLineEnd) const

    //
};
#include "Vector2D.tpp"

#endif // VECTOR2D_H