#pragma once

// file headers
#include <iostream>
#include <string>
#include "Vector2D.h"




namespace png {

    class Matrix3x3 {
    public:
        // Matrix data
        float m[9];     // 1D array representing 3x3 matrix
        float m2[3][3]; // 2D array representation

        // Constructors
        Matrix3x3();
        Matrix3x3(const float* pArr);
        Matrix3x3(float _00, float _01, float _02,
                  float _10, float _11, float _12,
                  float _20, float _21, float _22);

        // Assignment operators
        Matrix3x3& operator=(const Matrix3x3& rhs);
        Matrix3x3& operator*=(const Matrix3x3& rhs);

        // Matrix multiplication operator
        friend Matrix3x3 operator*(const Matrix3x3& lhs, const Matrix3x3& rhs);

        
        // Utility functions
        std::string TestMyMath(); // For testing purposes

        // indentity matrix
        static void Mtx33Identity(Matrix3x3& pResult);

        // translate
        static void Mtx33Translate(Matrix3x3& pResult, float x, float y);

        // scale
        static void Mtx33Scale(Matrix3x3& pResult, float x, float y);

        // rotate rad
        static void Mtx33RotRad(Matrix3x3& pResult, float angle);

        // rotate in deg
        static void Mtx33RotDeg(Matrix3x3& pResult, float angle);

        // transpose
        static void Mtx33Transpose(Matrix3x3& pResult, const Matrix3x3& pMtx);

        // inverse
        static void Mtx33Inverse(Matrix3x3* pResult, float* determinant, const Matrix3x3& pMtx);
    };




}

