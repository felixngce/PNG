// include files
#include "Matrix4x4.h"
#include "Vector2D.h"

#include <math.h>
#include <iostream>
#include <stdio.h>
#include <vector>
#include <stdlib.h>
#include <string.h>


// for rad
constexpr float PIOVER180 = 0.0174532925199432f;
constexpr float epsilon = 1e-6f;


namespace png {

    // default constructor
    Matrix4x4::Matrix4x4() : m{ 0.0f } {}

    // Constructor from array
    Matrix4x4::Matrix4x4(const float* pArr) {
        for (int i = 0; i < 16; ++i) {
            m[i] = pArr[i];
        }
    }

    // constructor
    Matrix4x4::Matrix4x4(float _00, float _01, float _02, float _03,
        float _10, float _11, float _12, float _13,
        float _20, float _21, float _22, float _23,
        float _30, float _31, float _32, float _33) {
        m[0] = _00; m[1] = _01; m[2] = _02; m[3] = _03;
        m[4] = _10; m[5] = _11; m[6] = _12; m[7] = _13;
        m[8] = _20; m[9] = _21; m[10] = _22; m[11] = _23;
        m[12] = _30; m[13] = _31; m[14] = _32; m[15] = _33;
    }

    // Assignment operator
    Matrix4x4& Matrix4x4::operator=(const Matrix4x4& rhs) {
        if (this != &rhs) {
            for (int i = 0; i < 16; ++i) {
                m[i] = rhs.m[i];
            }
        }
        return *this;
    }

    // Multiplication assignment operator
    Matrix4x4& Matrix4x4::operator*=(const Matrix4x4& rhs) {
        Matrix4x4 tmp;

        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                tmp.m[i * 4 + j] = m[i * 4 + 0] * rhs.m[0 * 4 + j] +
                    m[i * 4 + 1] * rhs.m[1 * 4 + j] +
                    m[i * 4 + 2] * rhs.m[2 * 4 + j] +
                    m[i * 4 + 3] * rhs.m[3 * 4 + j];
            }
        }

        *this = tmp;
        return *this;
    }

    // Multiplication operator
    Matrix4x4 operator*(const Matrix4x4& lhs, const Matrix4x4& rhs) {
        Matrix4x4 result;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                result.m[i * 4 + j] = lhs.m[i * 4 + 0] * rhs.m[0 * 4 + j] +
                    lhs.m[i * 4 + 1] * rhs.m[1 * 4 + j] +
                    lhs.m[i * 4 + 2] * rhs.m[2 * 4 + j] +
                    lhs.m[i * 4 + 3] * rhs.m[3 * 4 + j];
            }
        }
        return result;
    }

    // Set matrix to identity
    void Matrix4x4::Mtx44Identity(Matrix4x4& pResult) {
        pResult.m[0] = 1.0f; pResult.m[1] = 0.0f; pResult.m[2] = 0.0f; pResult.m[3] = 0.0f;
        pResult.m[4] = 0.0f; pResult.m[5] = 1.0f; pResult.m[6] = 0.0f; pResult.m[7] = 0.0f;
        pResult.m[8] = 0.0f; pResult.m[9] = 0.0f; pResult.m[10] = 1.0f; pResult.m[11] = 0.0f;
        pResult.m[12] = 0.0f; pResult.m[13] = 0.0f; pResult.m[14] = 0.0f; pResult.m[15] = 1.0f;
    }

    // Translation matrix
    void Matrix4x4::Mtx44Translate(Matrix4x4& pResult, float x, float y, float z) {
        Mtx44Identity(pResult);
        pResult.m[3] = x;
        pResult.m[7] = y;
        pResult.m[11] = z;
    }

    // Scaling matrix
    void Matrix4x4::Mtx44Scale(Matrix4x4& pResult, float x, float y, float z) {
        Mtx44Identity(pResult);
        pResult.m[0] = x;
        pResult.m[5] = y;
        pResult.m[10] = z;
    }

    // Rotation matrix in radians around an axis
    void Matrix4x4::Mtx44RotRad(Matrix4x4& pResult, float angle, float x, float y, float z) {
        float cosA = cos(angle);
        float sinA = sin(angle);
        float oneMinusCosA = 1.0f - cosA;

        pResult.m[0] = cosA + x * x * oneMinusCosA;
        pResult.m[1] = x * y * oneMinusCosA - z * sinA;
        pResult.m[2] = x * z * oneMinusCosA + y * sinA;
        pResult.m[3] = 0.0f;

        pResult.m[4] = y * x * oneMinusCosA + z * sinA;
        pResult.m[5] = cosA + y * y * oneMinusCosA;
        pResult.m[6] = y * z * oneMinusCosA - x * sinA;
        pResult.m[7] = 0.0f;

        pResult.m[8] = z * x * oneMinusCosA - y * sinA;
        pResult.m[9] = z * y * oneMinusCosA + x * sinA;
        pResult.m[10] = cosA + z * z * oneMinusCosA;
        pResult.m[11] = 0.0f;

        pResult.m[12] = 0.0f;
        pResult.m[13] = 0.0f;
        pResult.m[14] = 0.0f;
        pResult.m[15] = 1.0f;
    }

    // Rotation matrix in degrees
    void Matrix4x4::Mtx44RotDeg(Matrix4x4& pResult, float angle, float x, float y, float z) {
        Mtx44RotRad(pResult, angle * PIOVER180, x, y, z);
    }

    // Transpose matrix
    void Matrix4x4::Mtx44Transpose(Matrix4x4& pResult, const Matrix4x4& pMtx) {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                pResult.m[i * 4 + j] = pMtx.m[j * 4 + i];
            }
        }
    }

    // inverse matrix
    void Matrix4x4::Mtx44Inverse(Matrix4x4* pResult, float* determinant,
                                const Matrix4x4& pMtx) {
        // hvnt finish
    }

    // test matrix4x4
    void Matrix4x4::TestMat4x4() {
        // doing the tests here
        std::cout << "---- can print matrix 4x4 stuff ----" << std::endl;
        
    }



} // end namespace
