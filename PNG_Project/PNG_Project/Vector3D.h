#pragma once
#ifndef Vector3D_H
#define Vector3D_H

#include <math.h>

template<typename T>
class Vector3DType {
private:


public:

    T x, y, z; // 3D components
    // Struct representing a reflected line segment in 3D
    struct ReflectedLineSegment {
        Vector3DType<T> start;
        Vector3DType<T> end;
    };

    // Constructor
    Vector3DType(T x = T(0), T y = T(0), T z = T(0));

    ////////////////// OPERATORS //////////////////
    // Addition
    Vector3DType operator+(const Vector3DType& v) const;

    // Subtraction
    Vector3DType operator-(const Vector3DType& v) const;

    // Scalar Multiplication
    Vector3DType operator*(T scalar) const;

    // Scalar Division
    Vector3DType operator/(T scalar) const;



    ////////////////// CALCULATIONS //////////////////

        // Magnitude (also known as the length of the vector)
    T magnitude() const;

    // Normalize the vector (Standard Unit Vector)
    Vector3DType normalize() const;

    // Computing the normal of the vector (only meaningful in 3D)
    Vector3DType normalVector_Line() const;

    //Computing the normal of a Plane using 3 point (2 direction vectors)
    static Vector3DType<T> normalVector_Plane(const Vector3DType& point1, const Vector3DType& point2, const Vector3DType& point3);

    // Form the vector from two points
    static Vector3DType formVector(const Vector3DType& point1, const Vector3DType& point2);

    // Midpoint between two points
    static Vector3DType midPoint(const Vector3DType& point1, const Vector3DType& point2);

    // Dot Product
    static T dotProduct(const Vector3DType& point1, const Vector3DType& point2);

    // Cross product
    static Vector3DType crossProduct(const Vector3DType& point1, const Vector3DType& point2);

    // Check if lines are parallel
    static bool areParallel_LineToLine(const Vector3DType& line1Start, const Vector3DType& line1End,
        const Vector3DType& line2Start, const Vector3DType& line2End);

    // Check if a line is parallel to a plane (using line start, line end, and normal vector of the plane)
    static bool areParallel_LineToPlane(const Vector3DType& lineStart, const Vector3DType& lineEnd,
        const Vector3DType& planeNormal);

    // Check if two planes are parallel (using only normal vectors)
    static bool areParallel_PlaneToPlane(const Vector3DType& planeNormal1, const Vector3DType& planeNormal2);

    // Check if lines are perpendicular
    static bool arePerpendicular_LineToLine(const Vector3DType& line1Start, const Vector3DType& line1End,
        const Vector3DType& line2Start, const Vector3DType& line2End);

    // Check if a line is perpendicular to a plane
    static bool arePerpendicular_LineToPlane(const Vector3DType& lineStart, const Vector3DType& lineEnd, const Vector3DType& planeNormal);

    // Check if two planes are perpendicular
    static bool arePerpendicular_PlaneToPlane(const Vector3DType& planeNormal1, const Vector3DType& planeNormal2);


    ////////////////// ANGLE //////////////////
    // Calculate angle using cosine between two 3D vectors
    static T angle_3D(const Vector3DType& line1Start, const Vector3DType& line1End, const Vector3DType& line2Start, const Vector3DType& line2End);

    // Calculate angle between 2 lines in 3D
    static T angle_BetweenLines(const Vector3DType& line1Start, const Vector3DType& line1End, const Vector3DType& line2Start, const Vector3DType& line2End);

    // Calculate angle between a line and a Plane in 3D
    T angle_BetweenLinePlane(const Vector3DType& lineStart, const Vector3DType& lineEnd, const Vector3DType& planeNormal) const;

    // Calculate the angle between two planes using their normal vectors
    T angle_BetweenPlanes(const Vector3DType& planeNormal1, const Vector3DType& planeNormal2) const;

    // Conversion of angle from Radian to Degree
    T angle_RadtoDeg(const T angleRad) const;

    // Conversion of angle from Degree to Radian
    T angle_DegtoRad(const T angleDeg) const;



    ////////////////// DISTANCE //////////////////

    // Compute distance between two points in 3D
    static T distance_PointToPoint(const Vector3DType& point1, const Vector3DType& point2);

    // Compute distance between a point and a line in 3D
    T distance_PointToLine(const Vector3DType& point, const Vector3DType& lineStart, const Vector3DType& lineEnd) const;

    // Compute distance from a point to a plane in 3D
    T distance_PointToPlane(const Vector3DType& point, const Vector3DType& planePoint, const Vector3DType& planeNormal) const;

    // Compute distance between two lines in 3D (returns 0 if they intersect)
    T distance_LineToLine(const Vector3DType& line1Start, const Vector3DType& line1End,
        const Vector3DType& line2Start, const Vector3DType& line2End) const;

    // Compute distance from a line to a plane in 3D
    T distance_LineToPlane(const Vector3DType& lineStart, const Vector3DType& lineEnd,
        const Vector3DType& planePoint, const Vector3DType& planeNormal) const;

    // Compute distance between two planes in 3D (returns 0 if they are coincident)
    T distance_PlaneToPlane(const Vector3DType& planePoint1, const Vector3DType& planeNormal1,
        const Vector3DType& planePoint2, const Vector3DType& planeNormal2) const;



    ////////////////// ORTHOGONAL PROJECTIONS //////////////////
    // Orthogonal project a point onto a line in 3D
    static Vector3DType orthogonalProjection_PointToLine(const Vector3DType& point, const Vector3DType& lineStart, const Vector3DType& lineEnd);

    // Orthogonal project a point onto a plane in 3D
    Vector3DType orthogonalProjection_PointToPlane(const Vector3DType& point, const Vector3DType& planeNormal, const Vector3DType& planePoint) const;

    // Orthogonal project one line onto another line in 3D
    Vector3DType orthogonalProjection_LineToLine(const Vector3DType& line1Start, const Vector3DType& line1End, const Vector3DType& line2Start, const Vector3DType& line2End) const;

    // Orthogonal project a line onto a plane in 3D
    Vector3DType orthogonalProjection_LineToPlane(const Vector3DType& lineStart, const Vector3DType& lineEnd, const Vector3DType& planeNormal, const Vector3DType& planePoint) const;

    // Orthogonal project one plane onto another plane in 3D
    Vector3DType orthogonalProjection_PlaneToPlane(const Vector3DType& planeNormal1, const Vector3DType& planePoint1, const Vector3DType& planeNormal2, const Vector3DType& planePoint2) const;



    ////////////////// SKEW PROJECTIONS //////////////////
    // Skew project this vector onto another vector in 3D
    // Vector3DType skewProjection(const Vector3DType& v) const;



    ////////////////// REFLECTIONS //////////////////

    // Orthogonal reflection of a point about a line in 3D
    Vector3DType orthogonalReflection_PointToLine(const Vector3DType& point, const Vector3DType& lineStart, const Vector3DType& lineEnd) const;


    // Reflection of a line segment about another line segment in 3D
    ReflectedLineSegment reflection_LineToLine(const Vector3DType& lineStart1, const Vector3DType& lineEnd1,
        const Vector3DType& lineStart2, const Vector3DType& lineEnd2) const;

    // Reflection of a point about a plane in 3D
    Vector3DType reflection_PointToPlane(const Vector3DType& point, const Vector3DType& planeNormal, const Vector3DType& planePoint) const;

    // Reflection of a line segment about a plane in 3D
    ReflectedLineSegment reflection_LineToPlane(const Vector3DType& lineStart, const Vector3DType& lineEnd,
        const Vector3DType& planeNormal, const Vector3DType& planePoint) const;

    // Reflection of a plane about another plane in 3D
    ReflectedLineSegment reflection_PlaneToPlane(const Vector3DType& planePoint1, const Vector3DType& planeNormal1,
        const Vector3DType& planePoint2, const Vector3DType& planeNormal2) const;

    /*
    // Skew reflection of a point about a line in 3D
    Vector3DType skewReflection_PointToLine(const Vector3DType& point, const Vector3DType& lineStart, const Vector3DType& lineEnd) const;

    // Skew reflection of a line segment about another line segment in 3D
    ReflectedLineSegment skewReflection_LineToLine(const Vector3DType& lineStart, const Vector3DType& lineEnd,
                                                   const Vector3DType& axisLineStart, const Vector3DType& axisLineEnd) const;
    */

};

#include "Vector3D.tpp"


#endif // VECTOR3D_H