#pragma once
#ifndef Vector2D_H
#define Vector2D_H


constexpr float M_PI_2D = 3.14159265358979323846f;

class Vector2DType {

private:
    
    float x, y;

public:
  
  

    // Constructor
    Vector2DType(float x = 0.0f, float y = 0.0f);

    // Destructor
    ~Vector2DType();

    // Getter for x
    float getX() const;

    // Getter for y
    float getY() const;

    // Setter for x
    void setX(float newX);

    // Setter for y
    void setY(float newY);


    ////////////////// OPERATORS //////////////////
    // Addition
    Vector2DType operator+(const Vector2DType& v) const;

    // Subtraction
    Vector2DType operator-(const Vector2DType& v) const;

    // Scalar Multiplication
    Vector2DType operator*(float scalar) const;

    // Scalar Division
    Vector2DType operator/(float scalar) const;

    bool operator==(const Vector2DType& other) const;

    bool operator!=(const Vector2DType& other) const;



    ////////////////// CALCULATIONS //////////////////

    // Magnitude (also known as the length of the vector)
    float magnitude() const;

    // Normalize the vector (Standard Unit Vector)
     Vector2DType normalize(const Vector2DType& v);

    // Computing the normal of the vector
    Vector2DType normalVector() const;

    // Form the vector
     Vector2DType formVector(const Vector2DType& point1, const Vector2DType& point2);

    // Dot Product
     Vector2DType midPoint(const Vector2DType& lineStart, const Vector2DType& lineEnd);

    // Dot Product
     float dotProduct(const Vector2DType& point1, const Vector2DType& point2);

    // Gradient
     float gradientOfLine(const Vector2DType& point1, const Vector2DType& point2);

    // Check if lines are parallel
     bool areParallel(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End);

    // Check if lines are perpendicular
     bool arePerpendicular(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End);




    ////////////////// ANGLE //////////////////
    // Calculate angle between 2 lines 
     float angle_BetweenLines(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End);

    // Conversion of angle from Rad to Degreee
     float angle_RadtoDeg(const float angleRad);

    // Cnversion of angle from Degree to Radian
     float angle_DegtoRad(const float angleRad);



    ////////////////// DISTANCE //////////////////
    // Compute distance between two point
     float distance_PointToPoint(const Vector2DType& point1, const Vector2DType& point2);

    // Compute distance between point and line
     float distance_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd);

    // Compute distance between two lines (returns 0 if they intersect)
     float distance_LineToLine(const Vector2DType& line1Start, const Vector2DType& line1End, const Vector2DType& line2Start, const Vector2DType& line2End);


    ////////////////// ORTHOGORNAL PROJECTIONS //////////////////
    // Orthogonal project of point to line
     Vector2DType orthogonalProjection_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd);

      
    ////////////////// REFLECTIONS //////////////////
     // Orthogonal reflection of point to line
     Vector2DType reflection_PointToLine(const Vector2DType& point, const Vector2DType& lineStart, const Vector2DType& lineEnd);

     ///////////////// TEST CASES /////////////////
     void vector2dTestCases(); // Testing purpose

};

using Vec2 = Vector2DType;

#endif // Vector2DType_H