#pragma once
/*!*************************************************************************
\file   Vector2D.h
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
#ifndef Vector2D_H
#define Vector2D_H

#include <string>
constexpr float M_PI_2D = 3.14159265358979323846f;

class Vector2DType {

public:
    
    float x, y;
  
    /*****************************************************
     * @brief Constructor for Vector2DType.
     * @param x X-coordinate of the vector, default is 0.0f.
     * @param y Y-coordinate of the vector, default is 0.0f.
     *****************************************************/
    Vector2DType(float x = 0.0f, float y = 0.0f);

    /*****************************************************
    * @brief Destructor for Vector2DType.
    *****************************************************/
    ~Vector2DType();

    /*****************************************************
    * @brief Gets the X-coordinate of the vector.
    * @return The X-coordinate.
    *****************************************************/
    float getX() const;

    /*****************************************************
    * @brief Gets the Y-coordinate of the vector.
    * @return The Y-coordinate.
    *****************************************************/
    float getY() const;

    /*****************************************************
     * @brief Sets the X-coordinate of the vector.
     * @param newX The new X-coordinate.
     *****************************************************/
    void setX(float newX);

    /*****************************************************
     * @brief Sets the Y-coordinate of the vector.
     * @param newY The new Y-coordinate.
     *****************************************************/
    void setY(float newY);


     ////////////////// OPERATORS //////////////////
     /*****************************************************
     * @brief Adds two vectors.
     * @param v The vector to add.
     * @return The resulting vector from the addition.
     *****************************************************/
    Vector2DType operator+(const Vector2DType& v) const;

    /*****************************************************
     * @brief Subtracts one vector from another.
     * @param v The vector to subtract.
     * @return The resulting vector from the subtraction.
     *****************************************************/
    Vector2DType operator-(const Vector2DType& v) const;

    /*****************************************************
     * @brief Negate operator (unary minus).
     *
     * This operator negates both the x and y components of the vector.
     *
     * @return A new vector that is the negation of the current vector.
     *****************************************************/
    Vector2DType operator-() const;

    /*****************************************************
     * @brief Multiplies the vector by a scalar.
     * @param scalar The scalar to multiply by.
     * @return The resulting scaled vector.
     *****************************************************/
    Vector2DType operator*(float scalar) const;


    /*****************************************************
     * @brief Divides the vector by a scalar.
     * @param scalar The scalar to divide by.
     * @return The resulting vector after division.
     *****************************************************/
    Vector2DType operator/(float scalar) const;

    /*****************************************************
     * @brief Addition assignment operator (+=) for vectors.
     * @param v The vector to add.
     * @return A reference to the resulting vector.
     *****************************************************/
    Vector2DType& operator+=(const Vector2DType& v);

    /*****************************************************
     * @brief Subtraction assignment operator (-=) for vectors.
     * @param v The vector to subtract.
     * @return A reference to the resulting vector.
     *****************************************************/
    Vector2DType& operator-=(const Vector2DType& v);

    /*****************************************************
     * @brief Scalar multiplication assignment operator (*=).
     * @param scalar The scalar to multiply by.
     * @return A reference to the resulting vector.
     *****************************************************/
    Vector2DType& operator*=(float scalar);

    /*****************************************************
     * @brief Scalar division assignment operator (/=).
     * @param scalar The scalar to divide by.
     * @return A reference to the resulting vector.
     * @throws std::runtime_error if scalar is zero.
     *****************************************************/
    Vector2DType& operator/=(float scalar);

    /*****************************************************
     * @brief Compares if two vectors are equal.
     * @param other The vector to compare with.
     * @return True if the vectors are equal, false otherwise.
     *****************************************************/
    bool operator==(const Vector2DType& other) const;


    /*****************************************************
     * @brief Compares if two vectors are not equal.
     * @param other The vector to compare with.
     * @return True if the vectors are not equal, false otherwise.
     *****************************************************/
    bool operator!=(const Vector2DType& other) const;



    ////////////////// CALCULATIONS //////////////////

    /*****************************************************
     * @brief Computes the magnitude (length) of the vector.
     * @return The magnitude of the vector.
     *****************************************************/
    float magnitude() const;

    /*****************************************************
     * @brief Normalizes the vector.
     * @param v The vector to normalize.
     * @return The normalized vector (unit vector).
     *****************************************************/
     Vector2DType normalize(const Vector2DType& v);

     /*****************************************************
      * @brief Computes the normal vector (perpendicular vector).
      * @return The normal vector.
     *****************************************************/
     Vector2DType normalVector() const;

     /*****************************************************
      * @brief Forms a vector from two points.
      * @param point1 The starting point.
      * @param point2 The ending point.
      * @return The vector formed by the two points.
      *****************************************************/
     Vector2DType formVector(const Vector2DType& point1, const Vector2DType& point2);

     /*****************************************************
      * @brief Computes the midpoint between two points.
      * @param lineStart The starting point of the line.
      * @param lineEnd The ending point of the line.
      * @return The midpoint of the line.
      *****************************************************/
     Vector2DType midPoint(const Vector2DType& lineStart, const Vector2DType& lineEnd);

     /*****************************************************
      * @brief Computes the dot product of two vectors.
      * @param point1 The first vector.
      * @param point2 The second vector.
      * @return The dot product of the two vectors.
      *****************************************************/
     float dotProduct(const Vector2DType& point1, const Vector2DType& point2);

     /*****************************************************
      * @brief Computes the gradient of the line formed by two points.
      * @param point1 The starting point of the line.
      * @param point2 The ending point of the line.
      * @return The gradient of the line.
      *****************************************************/
     float gradientOfLine(const Vector2DType& point1, const Vector2DType& point2);

     /*****************************************************
      * @brief Checks if two lines are parallel.
      * @param line1Start The starting point of the first line.
      * @param line1End The ending point of the first line.
      * @param line2Start The starting point of the second line.
      * @param line2End The ending point of the second line.
      * @return True if the lines are parallel, false otherwise.
      *****************************************************/
     bool areParallel(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End);

     /*****************************************************
     * @brief Checks if two lines are perpendicular.
     * @param line1Start The starting point of the first line.
     * @param line1End The ending point of the first line.
     * @param line2Start The starting point of the second line.
     * @param line2End The ending point of the second line.
     * @return True if the lines are perpendicular, false otherwise.
     *****************************************************/
     bool arePerpendicular(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End);




    ////////////////// ANGLE //////////////////
    /*****************************************************
     * @brief Calculates the angle between two lines.
     * @param line1Start The starting point of the first line.
     * @param line1End The ending point of the first line.
     * @param line2Start The starting point of the second line.
     * @param line2End The ending point of the second line.
     * @return The angle between the two lines in radians.
     *****************************************************/
     float angle_BetweenLines(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End);

     /*****************************************************
      * @brief Converts an angle from radians to degrees.
      * @param angleRad The angle in radians.
      * @return The angle in degrees.
      *****************************************************/
     float angle_RadtoDeg(const float angleRad);


     /*****************************************************
      * @brief Converts an angle from degrees to radians.
      * @param angleDeg The angle in degrees.
      * @return The angle in radians.
      *****************************************************/
     float angle_DegtoRad(const float angleRad);



    ////////////////// DISTANCE //////////////////
    /*****************************************************
     * @brief Computes the distance between two points.
     * @param point1 The first point.
     * @param point2 The second point.
     * @return The distance between the two points.
     *****************************************************/
     float distance_PointToPoint(const Vector2DType& point1, const Vector2DType& point2);

     /*****************************************************
      * @brief Computes the distance between a point and a line.
      * @param point The point.
      * @param lineStart The starting point of the line.
      * @param lineEnd The ending point of the line.
      * @return The shortest distance between the point and the line.
      *****************************************************/
     float distance_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd);

     /*****************************************************
        * @brief Computes the distance between two lines.
        * @param line1Start The starting point of the first line.
        * @param line1End The ending point of the first line.
        * @param line2Start The starting point of the second line.
        * @param line2End The ending point of the second line.
        * @return The shortest distance between the two lines, or 0 if they intersect.
        *****************************************************/
     float distance_LineToLine(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End);


    ////////////////// ORTHOGORNAL PROJECTIONS //////////////////
    /*****************************************************
     * @brief Computes the orthogonal projection of a point onto a line.
     * @param point The point to project.
     * @param lineStart The starting point of the line.
     * @param lineEnd The ending point of the line.
     * @return The projected point on the line.
     *****************************************************/
     Vector2DType orthogonalProjection_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd);

      
    ////////////////// REFLECTIONS //////////////////
    /*****************************************************
     * @brief Computes the reflection of a point across a line.
     * @param point The point to reflect.
     * @param lineStart The starting point of the line.
     * @param lineEnd The ending point of the line.
     * @return The reflected point.
     *****************************************************/
     Vector2DType reflection_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd);

     ///////////////// TEST CASES /////////////////
    /*****************************************************
     * @brief Runs test cases for the vector operations.
     *****************************************************/
     std::string vector2dTestCases();

};

#endif // Vector2DType_H