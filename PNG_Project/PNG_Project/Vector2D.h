#pragma once
#ifndef Vector2D_H
#define Vector2D_H

#include <math.h>

#define M_PI 3.14159265358979323846


template<typename T>
struct Vector2DType {
    T x, y;


    struct ReflectedLineSegment {
        Vector2DType<T> start;
        Vector2DType<T> end;

    };


    // Constructor
    Vector2DType(T x = T(0), T y = T(0));


    ////////////////// OPERATORS //////////////////
        // Addition
    Vector2DType operator+(const Vector2DType& v) const;

    // Subtraction
    Vector2DType operator-(const Vector2DType& v) const;

    // Scalar Multiplication
    Vector2DType operator*(T scalar) const;

    // Scalar Division
    Vector2DType operator/(T scalar) const;



    ////////////////// CALCULATIONS //////////////////

        // Magnitude (also known as the length of the vector)
    T magnitude() const;

    // Normalize the vector (Standard Unit Vector)
    Vector2DType normalize() const;

    // Computing the normal of the vector
    Vector2DType normalVector() const;

    // Form the vector
    Vector2DType formVector(const Vector2DType& point1, const Vector2DType& point2) const;

    // Dot Product
    Vector2DType<T> midPoint(const Vector2DType& lineStart, const Vector2DType& lineEnd) const;

    // Dot Product
    T dotProduct(const Vector2DType& point1, const Vector2DType& point2) const;

    // Gradient
    T gradientOfLine(const Vector2DType& point1, const Vector2DType& point2) const;

    // Check if lines are parallel
    bool areParallel(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const;

    // Check if lines are perpendicular
    bool arePerpendicular(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const;




    ////////////////// ANGLE //////////////////
        // Calculate angle using Sine (3D)
    T angle_3D(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const;

    // Calculate angle using Cosine
    T angle_2D(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const;

    // Calculate angle between 2 lines 
    T angle_BetweenLines(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const;

    // Conversion of angle from Rad to Degreee
    T angle_RadtoDeg(const T angleRad) const;

    // Cnversion of angle from Degree to Radian
    T angle_DegtoRad(const T angleRad) const;


    ////////////////// DISTANCE //////////////////
        // Compute distance between two point
    T distance_PointToPoint(const Vector2DType& point1, const Vector2DType& point2) const;

    // Compute distance between point and line
    T distance_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd) const;

    // Compute distance between two lines (returns 0 if they intersect)
    T distance_LineToLine(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End) const;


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
    //ReflectedLineSegment Vector2DType<T>::skewReflection_LineToLine(const Vector2DType& lineStart, const Vector2DType& lineEnd, 
    //                                                            const Vector2DType& axisLineStart, const Vector2DType& axisLineEnd) const

    //
};

using Vec2 = Vector2DType<float>;
#include "Vector2D.tpp"

#endif // Vector2DType_H