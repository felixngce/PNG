#pragma once
/*!************************************************************************
\file   Vector3D.h
\author Sherrayne Chloe Tay, tay.h, 2301525
\par    tay.h@digipen.edu
\date   01/10/2024

\brief
This file defines the Vector3DType class, which represents a 3D vector
with various operations such as vector addition, subtraction, scalar multiplication,
dot product, cross product, and geometric calculations involving distances, angles, and projections.

The functions include:
- Constructors and destructors for vector initialization and cleanup.
- Getter and setter functions for accessing and modifying vector components.
- Operator overloads for basic vector operations.
- Functions for checking if vectors, lines, and planes are parallel or perpendicular.
- Functions for calculating angles, distances, and performing orthogonal projections.
- Reflection functions to compute the reflection of points about lines and planes.

**************************************************************************/
#ifndef Vector3D_H
#define Vector3D_H
#include <string>

constexpr float M_PI_3D = 3.14159265358979323846f;

class Vector3DType {
private:
    float x, y, z; // 3D components

public:

    /***************************************************
     * @brief Constructor for Vector3DType.
     * @param x Initial value for the x component (default is 0.0f).
     * @param y Initial value for the y component (default is 0.0f).
     * @param z Initial value for the z component (default is 0.0f).
     ***************************************************/
    Vector3DType(float x = 0.0f, float y = 0.0f, float z = 0.0f);

    /***************************************************
     * @brief Destructor for Vector3DType.
     ***************************************************/
    ~Vector3DType();

    /***************************************************
     * @brief Getter for x component.
     * @return The x component of the vector.
     ***************************************************/
    float getX() const;

    /***************************************************
     * @brief Getter for y component.
     * @return The y component of the vector.
     ***************************************************/
    float getY() const;

    /***************************************************
     * @brief Getter for z component.
     * @return The z component of the vector.
     ***************************************************/
    float getZ() const;

    /***************************************************
     * @brief Setter for x component.
     * @param newX The new value for the x component.
     ***************************************************/
    void setX(float newX);

    /***************************************************
     * @brief Setter for y component.
     * @param newY The new value for the y component.
     ***************************************************/
    void setY(float newY);

    /***************************************************
     * @brief Setter for z component.
     * @param newZ The new value for the z component.
     ***************************************************/
    void setZ(float newZ);



    ////////////////// OPERATORS //////////////////
    /***************************************************
     * @brief Addition operator.
     * @param v The vector to add.
     * @return The resulting vector after addition.
     ***************************************************/
    Vector3DType operator+(const Vector3DType& v) const;

    /***************************************************
     * @brief Subtraction operator.
     * @param v The vector to subtract.
     * @return The resulting vector after subtraction.
     ***************************************************/
    Vector3DType operator-(const Vector3DType& v) const;

    /***************************************************
     * @brief Unary negation operator.
     * @return The negated vector.
     ***************************************************/
    Vector3DType operator-() const;

    /***************************************************
     * @brief Scalar multiplication operator.
     * @param scalar The scalar to multiply with.
     * @return The resulting vector after scalar multiplication.
     ***************************************************/
    Vector3DType operator*(float scalar) const;

    /***************************************************
    * @brief Scalar division operator.
    * @param scalar The scalar to divide by.
    * @return The resulting vector after scalar division.
    * @throw std::runtime_error If scalar is zero.
    ***************************************************/
    Vector3DType operator/(float scalar) const;

    /*****************************************************
 * @brief Addition assignment operator
 *
 * Adds the components of the other vector to this vector.
 *
 * @param other The vector to add.
 * @return A reference to the updated vector.
 *****************************************************/
    Vector3DType& operator+=(const Vector3DType& other);

    /*****************************************************
     * @brief Subtraction assignment operator
     *
     * Subtracts the components of the other vector from this vector.
     *
     * @param other The vector to subtract.
     * @return A reference to the updated vector.
     *****************************************************/
    Vector3DType& operator-=(const Vector3DType& other);

    /*****************************************************
     * @brief Scalar multiplication assignment operator
     *
     * Multiplies the components of the vector by the scalar.
     *
     * @param scalar The scalar to multiply by.
     * @return A reference to the updated vector.
     *****************************************************/
    Vector3DType& operator*=(float scalar);

    /*****************************************************
     * @brief Scalar division assignment operator
     *
     * Divides the components of the vector by the scalar.
     *
     * @param scalar The scalar to divide by.
     * @return A reference to the updated vector.
     * @throws std::invalid_argument If scalar is zero.
     *****************************************************/
    Vector3DType& operator/=(float scalar);

    /***************************************************
     * @brief Equality comparison operator.
     * @param other The vector to compare with.
     * @return True if the vectors are equal, false otherwise.
     ***************************************************/
    bool operator==(const Vector3DType& other) const;

    /***************************************************
     * @brief Inequality comparison operator.
     * @param other The vector to compare with.
     * @return True if the vectors are not equal, false otherwise.
     ***************************************************/
    bool operator!=(const Vector3DType& other) const;


    ////////////////// CALCULATIONS //////////////////

        /***************************************************
         * @brief Calculates the magnitude (length) of the vector.
         * @return The magnitude of the vector.
         ***************************************************/
    float magnitude() const;

    /***************************************************
     * @brief Normalizes the vector to form a standard unit vector.
     * @param v The vector to normalize.
     * @return The normalized vector.
     ***************************************************/
     Vector3DType normalize(const Vector3DType& v);

    /***************************************************
    * @brief Computes the normal vector of a plane defined by three points.
    * @param point1 First point on the plane.
    * @param point2 Second point on the plane.
    * @param point3 Third point on the plane.
    * @return The normal vector of the plane.
    ***************************************************/
     Vector3DType normalVector_Plane(const Vector3DType& point1, const Vector3DType& point2, const Vector3DType& point3);

    /***************************************************
     * @brief Forms a vector from two points.
     * @param point1 The starting point.
     * @param point2 The ending point.
     * @return The vector formed from the two points.
     ***************************************************/
     Vector3DType formVector(const Vector3DType& point1, const Vector3DType& point2);

    /***************************************************
     * @brief Calculates the midpoint between two points.
     * @param point1 The first point.
     * @param point2 The second point.
     * @return The midpoint between the two points.
     ***************************************************/
     Vector3DType midPoint(const Vector3DType& point1, const Vector3DType& point2);

    /***************************************************
     * @brief Computes the dot product of two vectors.
     * @param point1 The first vector.
     * @param point2 The second vector.
     * @return The dot product of the two vectors.
     ***************************************************/
     float dotProduct(const Vector3DType& point1, const Vector3DType& point2);

    /***************************************************
     * @brief Computes the cross product of two vectors.
     * @param point1 The first vector.
     * @param point2 The second vector.
     * @return The cross product of the two vectors.
     ***************************************************/
     Vector3DType crossProduct(const Vector3DType& point1, const Vector3DType& point2);

    /***************************************************
     * @brief Checks if two lines are parallel.
     * @param line1Start The starting point of the first line.
     * @param line1End The ending point of the first line.
     * @param line2Start The starting point of the second line.
     * @param line2End The ending point of the second line.
     * @return True if the lines are parallel, false otherwise.
     ***************************************************/
     bool areParallel_LineToLine(const Vector3DType& line1Start, const Vector3DType& line1End,
        const Vector3DType& line2Start, const Vector3DType& line2End);

    /***************************************************
     * @brief Checks if a line is parallel to a plane.
     * @param lineStart The starting point of the line.
     * @param lineEnd The ending point of the line.
     * @param planeNormal The normal vector of the plane.
     * @return True if the line is parallel to the plane, false otherwise.
     ***************************************************/
     bool areParallel_LineToPlane(const Vector3DType& lineStart, const Vector3DType& lineEnd,
        const Vector3DType& planeNormal);

    /***************************************************
     * @brief Checks if two planes are parallel.
     * @param planeNormal1 The normal vector of the first plane.
     * @param planeNormal2 The normal vector of the second plane.
     * @return True if the planes are parallel, false otherwise.
     ***************************************************/
     bool areParallel_PlaneToPlane(const Vector3DType& planeNormal1, const Vector3DType& planeNormal2);

    /***************************************************
     * @brief Checks if two lines are perpendicular.
     * @param line1Start The starting point of the first line.
     * @param line1End The ending point of the first line.
     * @param line2Start The starting point of the second line.
     * @param line2End The ending point of the second line.
     * @return True if the lines are perpendicular, false otherwise.
     ***************************************************/
     bool arePerpendicular_LineToLine(const Vector3DType& line1Start, const Vector3DType& line1End,
        const Vector3DType& line2Start, const Vector3DType& line2End);

    /***************************************************
     * @brief Checks if a line is perpendicular to a plane.
     * @param lineStart The starting point of the line.
     * @param lineEnd The ending point of the line.
     * @param planeNormal The normal vector of the plane.
     * @return True if the line is perpendicular to the plane, false otherwise.
     ***************************************************/
     bool arePerpendicular_LineToPlane(const Vector3DType& lineStart, const Vector3DType& lineEnd, const Vector3DType& planeNormal);

    /***************************************************
     * @brief Checks if two planes are perpendicular.
     * @param planeNormal1 The normal vector of the first plane.
     * @param planeNormal2 The normal vector of the second plane.
     * @return True if the planes are perpendicular, false otherwise.
     ***************************************************/
     bool arePerpendicular_PlaneToPlane(const Vector3DType& planeNormal1, const Vector3DType& planeNormal2);


    ////////////////// ANGLE //////////////////
    /***************************************************
     * @brief Calculates the angle between two lines.
     * @param line1Start The starting point of the first line.
     * @param line1End The ending point of the first line.
     * @param line2Start The starting point of the second line.
     * @param line2End The ending point of the second line.
     * @return The angle between the two lines in radians.
     ***************************************************/
     float angle_BetweenLines(const Vector3DType& line1Start, const Vector3DType& line1End, const Vector3DType& line2Start, const Vector3DType& line2End);

    /***************************************************
     * @brief Calculates the angle between a line and a plane.
     * @param lineStart The starting point of the line.
     * @param lineEnd The ending point of the line.
     * @param planeNormal The normal vector of the plane.
     * @return The angle between the line and the plane in radians.
     ***************************************************/
     float angle_BetweenLinePlane(const Vector3DType& lineStart, const Vector3DType& lineEnd, const Vector3DType& planeNormal);

    /***************************************************
     * @brief Calculates the angle between two planes using their normal vectors.
     * @param planeNormal1 The normal vector of the first plane.
     * @param planeNormal2 The normal vector of the second plane.
     * @return The angle between the two planes in radians.
     ***************************************************/
     float angle_BetweenPlanes(const Vector3DType& planeNormal1, const Vector3DType& planeNormal2);

    /***************************************************
     * @brief Converts an angle from radians to degrees.
     * @param angleRad The angle in radians.
     * @return The angle converted to degrees.
     ***************************************************/
     float angle_RadtoDeg(const float angleRad);

    /***************************************************
     * @brief Converts an angle from degrees to radians.
     * @param angleDeg The angle in degrees.
     * @return The angle converted to radians.
     ***************************************************/
     float angle_DegtoRad(const float angleDeg);



    ////////////////// DISTANCE //////////////////
    /***************************************************
     * @brief Computes the distance between two points in 3D.
     * @param point1 The first point.
     * @param point2 The second point.
     * @return The distance between the two points.
     ***************************************************/
     float distance_PointToPoint(const Vector3DType& point1, const Vector3DType& point2);

    /***************************************************
     * @brief Computes the distance between a point and a line in 3D.
     * @param point The point.
     * @param lineStart The starting point of the line.
     * @param lineEnd The ending point of the line.
     * @return The distance from the point to the line.
     ***************************************************/
     float distance_PointToLine(const Vector3DType& point, const Vector3DType& lineStart, const Vector3DType& lineEnd);

    /***************************************************
     * @brief Computes the distance from a point to a plane in 3D.
     * @param point The point.
     * @param planePoint A point on the plane.
     * @param planeNormal The normal vector of the plane.
     * @return The distance from the point to the plane.
     ***************************************************/
     float distance_PointToPlane(const Vector3DType& point, const Vector3DType& planePoint, const Vector3DType& planeNormal);

    /***************************************************
     * @brief Computes the distance between two lines in 3D.
     * @param line1Start The starting point of the first line.
     * @param line1End The ending point of the first line.
     * @param line2Start The starting point of the second line.
     * @param line2End The ending point of the second line.
     * @return The distance between the two lines (returns 0 if they intersect).
     ***************************************************/
     float distance_LineToLine(const Vector3DType& line1Start, const Vector3DType& line1End,
        const Vector3DType& line2Start, const Vector3DType& line2End);

    /***************************************************
     * @brief Computes the distance from a line to a plane in 3D.
     * @param lineStart The starting point of the line.
     * @param lineEnd The ending point of the line.
     * @param planePoint A point on the plane.
     * @param planeNormal The normal vector of the plane.
     * @return The distance from the line to the plane.
     ***************************************************/
     float distance_LineToPlane(const Vector3DType& lineStart, const Vector3DType& lineEnd,
        const Vector3DType& planePoint, const Vector3DType& planeNormal);

    /***************************************************
     * @brief Computes the distance between two planes in 3D.
     * @param planePoint1 A point on the first plane.
     * @param planeNormal1 The normal vector of the first plane.
     * @param planePoint2 A point on the second plane.
     * @param planeNormal2 The normal vector of the second plane.
     * @return The distance between the two planes (returns 0 if they are coincident).
     ***************************************************/
     float distance_PlaneToPlane(const Vector3DType& planePoint1, const Vector3DType& planeNormal1,
        const Vector3DType& planePoint2, const Vector3DType& planeNormal2);



    ////////////////// ORTHOGONAL PROJECTIONS //////////////////
    /***************************************************
     * @brief Orthogonally projects a point onto a line in 3D.
     * @param point The point to be projected.
     * @param lineStart The starting point of the line.
     * @param lineEnd The ending point of the line.
     * @return The orthogonal projection of the point onto the line.
     ***************************************************/
     Vector3DType orthogonalProjection_PointToLine(const Vector3DType& point, const Vector3DType& lineStart, const Vector3DType& lineEnd);

    /***************************************************
     * @brief Orthogonally projects a point onto a plane in 3D.
     * @param point The point to be projected.
     * @param planeNormal The normal vector of the plane.
     * @param planePoint A point on the plane.
     * @return The orthogonal projection of the point onto the plane.
     ***************************************************/
     Vector3DType orthogonalProjection_PointToPlane(const Vector3DType& point, const Vector3DType& planeNormal, const Vector3DType& planePoint);



    ////////////////// REFLECTIONS //////////////////
    /***************************************************
     * @brief Computes the orthogonal reflection of a point about a line in 3D.
     * @param point The point to be reflected.
     * @param lineStart The starting point of the line.
     * @param lineEnd The ending point of the line.
     * @return The reflection of the point about the line.
     ***************************************************/
     Vector3DType reflection_PointToLine(const Vector3DType& point, const Vector3DType& lineStart, const Vector3DType& lineEnd);


    /***************************************************
     * @brief Computes the reflection of a point about a plane in 3D.
     * @param point The point to be reflected.
     * @param planeNormal The normal vector of the plane.
     * @param planePoint A point on the plane.
     * @return The reflection of the point about the plane.
     ***************************************************/
     Vector3DType reflection_PointToPlane(const Vector3DType& point, const Vector3DType& planeNormal, const Vector3DType& planePoint);



     ////////////////// TEST CASES //////////////////
     /***************************************************
    * @brief Test Cases
    ***************************************************/
     //std::string vector3dTestCases();
};

using Vec3 = Vector3DType;


#endif // VECTOR3D_H