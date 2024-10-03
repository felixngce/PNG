/*!************************************************************************
\file   Matrix4x4.cpp
\author Yu XiaoTing, xiaoting.yu, 2301512
\para xiaoting.yu@digipen.edu
\date   01/10/2024

\brief
This file defines the matrix4x4 class

The functions consist of:
- Matrix4x4()
constructor

- Matrix4x4(const float* pArr)
constructor

- Matrix4x4
Constructor that initializes matrix with individual values.

- Matrix4x4::operator=
Assignment operator to copy values from another matrix.

- Matrix4x4::operator*=
Multiplication assignment operator to multiply two
matrices and assign the result to this matrix.

- operator*
Multiplication operator to multiply the matrices and return the result.

- Mtx44Identity
Sets the given matrix to the identity matrix.

- Mtx44Translate
Creates a translation matrix that moves points by a specified amount in x, y and z.

- Mtx443Scale
Creates a scaling matrix that scales points by a specified amount in x, y and z

- Mtx44RotRad
Creates a rotation matrix for a specified angle in radians.

- Mtx44RotDeg
Creates a rotation matrix for a specified angle in degrees.

- Mtx44Transpose
Calculates the transpose of the given matrix.

- Mtx44Inverse
Calculates the inverse of the given matrix and its determinant.

- TestMat4x4()
Prints the matrix to a string for testing purposes.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
**************************************************************************/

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

// epsilon
constexpr float epsilon = 1e-6f;


namespace png {

    /**************************************************************************/
    /*!
        \brief
        Default constructor that initializes matrix to zero.
    */
    /**************************************************************************/
    Matrix4x4::Matrix4x4() : m{ 0.0f } {}

    /**************************************************************************/
    /*!
        \brief
        Constructor that initializes matrix with values from a given array.

        \param pArr
        Pointer to an array of 16 floats representing matrix elements.
    */
    /**************************************************************************/
    Matrix4x4::Matrix4x4(const float* pArr) {
        for (int i = 0; i < 16; ++i) {
            m[i] = pArr[i];
        }
    }

    /**************************************************************************/
    /*!
        \brief
        Constructor that initializes matrix with individual values.

        \param _00, _01, _02, _03,
                _10, _11, _12, _13,
                _20, _21, _22, _23,
                _30, _31, _32, _33
        Individual float values representing each element in the matrix.
    */
    /**************************************************************************/
    Matrix4x4::Matrix4x4(float _00, float _01, float _02, float _03,
        float _10, float _11, float _12, float _13,
        float _20, float _21, float _22, float _23,
        float _30, float _31, float _32, float _33) {
        m[0] = _00; m[1] = _01; m[2] = _02; m[3] = _03;
        m[4] = _10; m[5] = _11; m[6] = _12; m[7] = _13;
        m[8] = _20; m[9] = _21; m[10] = _22; m[11] = _23;
        m[12] = _30; m[13] = _31; m[14] = _32; m[15] = _33;
    }

    /**************************************************************************/
    /*!
        \brief
        Assignment operator to copy values from another matrix.

        \param rhs
        The matrix to copy values from.

        \return
        A reference to this matrix with the copied values.
    */
    /**************************************************************************/
    Matrix4x4& Matrix4x4::operator=(const Matrix4x4& rhs) {
        if (this != &rhs) {
            for (int i = 0; i < 16; ++i) {
                m[i] = rhs.m[i];
            }
        }
        return *this;
    }

    /**************************************************************************/
    /*!
        \brief
        Multiplication assignment operator to multiply the
        matrices and assign the result to this matrix.

        \param rhs
        The matrix to multiply with.

        \return
        A reference to this matrix after multiplication.
    */
    /**************************************************************************/
    Matrix4x4& Matrix4x4::operator*=(const Matrix4x4& rhs) {
        Matrix4x4 tmp;

        tmp.m[0] = m[0] * rhs.m[0] + m[1] * rhs.m[4] + m[2] * rhs.m[8] + m[3] * rhs.m[12];
        tmp.m[1] = m[0] * rhs.m[1] + m[1] * rhs.m[5] + m[2] * rhs.m[9] + m[3] * rhs.m[13];
        tmp.m[2] = m[0] * rhs.m[2] + m[1] * rhs.m[6] + m[2] * rhs.m[10] + m[3] * rhs.m[14];
        tmp.m[3] = m[0] * rhs.m[3] + m[1] * rhs.m[7] + m[2] * rhs.m[11] + m[3] * rhs.m[15];

        tmp.m[4] = m[4] * rhs.m[0] + m[5] * rhs.m[4] + m[6] * rhs.m[8] + m[7] * rhs.m[12];
        tmp.m[5] = m[4] * rhs.m[1] + m[5] * rhs.m[5] + m[6] * rhs.m[9] + m[7] * rhs.m[13];
        tmp.m[6] = m[4] * rhs.m[2] + m[5] * rhs.m[6] + m[6] * rhs.m[10] + m[7] * rhs.m[14];
        tmp.m[7] = m[4] * rhs.m[3] + m[5] * rhs.m[7] + m[6] * rhs.m[11] + m[7] * rhs.m[15];

        tmp.m[8] = m[8] * rhs.m[0] + m[9] * rhs.m[4] + m[10] * rhs.m[8] + m[11] * rhs.m[12];
        tmp.m[9] = m[8] * rhs.m[1] + m[9] * rhs.m[5] + m[10] * rhs.m[9] + m[11] * rhs.m[13];
        tmp.m[10] = m[8] * rhs.m[2] + m[9] * rhs.m[6] + m[10] * rhs.m[10] + m[11] * rhs.m[14];
        tmp.m[11] = m[8] * rhs.m[3] + m[9] * rhs.m[7] + m[10] * rhs.m[11] + m[11] * rhs.m[15];

        tmp.m[12] = m[12] * rhs.m[0] + m[13] * rhs.m[4] + m[14] * rhs.m[8] + m[15] * rhs.m[12];
        tmp.m[13] = m[12] * rhs.m[1] + m[13] * rhs.m[5] + m[14] * rhs.m[9] + m[15] * rhs.m[13];
        tmp.m[14] = m[12] * rhs.m[2] + m[13] * rhs.m[6] + m[14] * rhs.m[10] + m[15] * rhs.m[14];
        tmp.m[15] = m[12] * rhs.m[3] + m[13] * rhs.m[7] + m[14] * rhs.m[11] + m[15] * rhs.m[15];

        *this = tmp;
        return *this;
    }

    /**************************************************************************/
    /*!
        \brief
        Multiplication operator to multiply two matrices and return the result.

        \param lhs
        The left-hand side matrix.

        \param rhs
        The right-hand side matrix.

        \return
        A new matrix containing the result of the multiplication.
    */
    /**************************************************************************/
    Matrix4x4 operator*(const Matrix4x4& lhs, const Matrix4x4& rhs) {
        Matrix4x4 result;

        result.m[0] = lhs.m[0] * rhs.m[0] + lhs.m[1] * rhs.m[4] + lhs.m[2] * rhs.m[8] + lhs.m[3] * rhs.m[12];
        result.m[1] = lhs.m[0] * rhs.m[1] + lhs.m[1] * rhs.m[5] + lhs.m[2] * rhs.m[9] + lhs.m[3] * rhs.m[13];
        result.m[2] = lhs.m[0] * rhs.m[2] + lhs.m[1] * rhs.m[6] + lhs.m[2] * rhs.m[10] + lhs.m[3] * rhs.m[14];
        result.m[3] = lhs.m[0] * rhs.m[3] + lhs.m[1] * rhs.m[7] + lhs.m[2] * rhs.m[11] + lhs.m[3] * rhs.m[15];

        result.m[4] = lhs.m[4] * rhs.m[0] + lhs.m[5] * rhs.m[4] + lhs.m[6] * rhs.m[8] + lhs.m[7] * rhs.m[12];
        result.m[5] = lhs.m[4] * rhs.m[1] + lhs.m[5] * rhs.m[5] + lhs.m[6] * rhs.m[9] + lhs.m[7] * rhs.m[13];
        result.m[6] = lhs.m[4] * rhs.m[2] + lhs.m[5] * rhs.m[6] + lhs.m[6] * rhs.m[10] + lhs.m[7] * rhs.m[14];
        result.m[7] = lhs.m[4] * rhs.m[3] + lhs.m[5] * rhs.m[7] + lhs.m[6] * rhs.m[11] + lhs.m[7] * rhs.m[15];

        result.m[8] = lhs.m[8] * rhs.m[0] + lhs.m[9] * rhs.m[4] + lhs.m[10] * rhs.m[8] + lhs.m[11] * rhs.m[12];
        result.m[9] = lhs.m[8] * rhs.m[1] + lhs.m[9] * rhs.m[5] + lhs.m[10] * rhs.m[9] + lhs.m[11] * rhs.m[13];
        result.m[10] = lhs.m[8] * rhs.m[2] + lhs.m[9] * rhs.m[6] + lhs.m[10] * rhs.m[10] + lhs.m[11] * rhs.m[14];
        result.m[11] = lhs.m[8] * rhs.m[3] + lhs.m[9] * rhs.m[7] + lhs.m[10] * rhs.m[11] + lhs.m[11] * rhs.m[15];

        result.m[12] = lhs.m[12] * rhs.m[0] + lhs.m[13] * rhs.m[4] + lhs.m[14] * rhs.m[8] + lhs.m[15] * rhs.m[12];
        result.m[13] = lhs.m[12] * rhs.m[1] + lhs.m[13] * rhs.m[5] + lhs.m[14] * rhs.m[9] + lhs.m[15] * rhs.m[13];
        result.m[14] = lhs.m[12] * rhs.m[2] + lhs.m[13] * rhs.m[6] + lhs.m[14] * rhs.m[10] + lhs.m[15] * rhs.m[14];
        result.m[15] = lhs.m[12] * rhs.m[3] + lhs.m[13] * rhs.m[7] + lhs.m[14] * rhs.m[11] + lhs.m[15] * rhs.m[15];

        return result;
    }

    /**************************************************************************/
    /*!
        \brief
        Sets the given matrix to the identity matrix.

        \param pResult
        Reference to the matrix that will be set to identity.
    */
    /**************************************************************************/
    void Matrix4x4::Mtx44Identity(Matrix4x4& pResult) {
        pResult.m[0] = 1.0f; pResult.m[1] = 0.0f; pResult.m[2] = 0.0f; pResult.m[3] = 0.0f;
        pResult.m[4] = 0.0f; pResult.m[5] = 1.0f; pResult.m[6] = 0.0f; pResult.m[7] = 0.0f;
        pResult.m[8] = 0.0f; pResult.m[9] = 0.0f; pResult.m[10] = 1.0f; pResult.m[11] = 0.0f;
        pResult.m[12] = 0.0f; pResult.m[13] = 0.0f; pResult.m[14] = 0.0f; pResult.m[15] = 1.0f;
    }

    /**************************************************************************/
    /*!
        \brief
        Creates a translation matrix that moves points by a specified amount in x and y.

        \param pResult
        Reference to the matrix that will store the translation matrix.

        \param x
        The amount of translation along the x-axis.

        \param y
        The amount of translation along the y-axis.

        \param z
        The amount of translation along the z-axis.
    */
    /**************************************************************************/
    void Matrix4x4::Mtx44Translate(Matrix4x4& pResult, float x, float y, float z) {
        Mtx44Identity(pResult);
        pResult.m[3] = x;
        pResult.m[7] = y;
        pResult.m[11] = z;
    }

    /**************************************************************************/
    /*!
        \brief
        Creates a scaling matrix that scales points by a specified amount in x and y.

        \param pResult
        Reference to the matrix that will store the scaling matrix.

        \param x
        The scaling factor along the x-axis.

        \param y
        The scaling factor along the y-axis.

        \param z
        The scaling factor along the z-axis.
    */
    /**************************************************************************/
    void Matrix4x4::Mtx44Scale(Matrix4x4& pResult, float x, float y, float z) {
        Mtx44Identity(pResult);
        pResult.m[0] = x;
        pResult.m[5] = y;
        pResult.m[10] = z;
    }

    /**************************************************************************/
    /*!
        \brief
        Creates a rotation matrix for a specified angle in radians.

        \param pResult
        Reference to the matrix that will store the rotation matrix.

        \param angle
        The rotation angle in radians.
    */
    /**************************************************************************/
    void Matrix4x4::Mtx44RotRad(Matrix4x4& pResult, float angle) {
        float cosA = cos(angle);
        float sinA = sin(angle);
        float oneMinusCosA = 1.0f - cosA;

        if (fabs(cosA) < epsilon) {
            cosA = 0.0;
        }
        if (fabs(sinA) < epsilon) {
            sinA = 0.0;
        }

        pResult.m[0] = cosA;  pResult.m[1] = -sinA; pResult.m[2] = 0.0f; pResult.m[3] = 0.0f;
        pResult.m[4] = sinA;  pResult.m[5] = cosA;  pResult.m[6] = 0.0f; pResult.m[7] = 0.0f;
        pResult.m[8] = 0.0f;  pResult.m[9] = 0.0f;  pResult.m[10] = 1.0f; pResult.m[11] = 0.0f;
        pResult.m[12] = 0.0f;  pResult.m[13] = 0.0f;  pResult.m[14] = 0.0f; pResult.m[15] = 1.0f;
    }

    /**************************************************************************/
    /*!
        \brief
        Creates a rotation matrix for a specified angle in degrees.

        \param pResult
        Reference to the matrix that will store the rotation matrix.

        \param angle
        The rotation angle in degrees.
    */
    /**************************************************************************/
    void Matrix4x4::Mtx44RotDeg(Matrix4x4& pResult, float angle) {
        Mtx44RotRad(pResult, angle * PIOVER180);
    }

    /**************************************************************************/
    /*!
        \brief
        Calculates the transpose of the given matrix.

        \param pResult
        Reference to the matrix that will store the transposed matrix.

        \param pMtx
        Reference to the matrix that will be transposed.
    */
    /**************************************************************************/
    void Matrix4x4::Mtx44Transpose(Matrix4x4& pResult, const Matrix4x4& pMtx) {
        pResult.m[0] = pMtx.m[0];  pResult.m[1] = pMtx.m[4];  pResult.m[2] = pMtx.m[8];  pResult.m[3] = pMtx.m[12];
        pResult.m[4] = pMtx.m[1];  pResult.m[5] = pMtx.m[5];  pResult.m[6] = pMtx.m[9];  pResult.m[7] = pMtx.m[13];
        pResult.m[8] = pMtx.m[2];  pResult.m[9] = pMtx.m[6];  pResult.m[10] = pMtx.m[10]; pResult.m[11] = pMtx.m[14];
        pResult.m[12] = pMtx.m[3];  pResult.m[13] = pMtx.m[7];  pResult.m[14] = pMtx.m[11]; pResult.m[15] = pMtx.m[15];
    }

    /**************************************************************************/
    /*!
        \brief
        Calculates the inverse of the given matrix and its determinant.

        \param pResult
        Pointer to the matrix that will store the inverse of the input matrix.

        \param determinant
        Pointer to a float that will store the determinant of the matrix.

        \param pMtx
        Reference to the matrix to be inverted.
    */
    /**************************************************************************/
    void Matrix4x4::Mtx44Inverse(Matrix4x4* pResult, float* determinant, const Matrix4x4& pMtx) {
        // Calculate determinant
        *determinant = pMtx.m[0] * (pMtx.m[5] * (pMtx.m[10] * pMtx.m[15] - pMtx.m[14] * pMtx.m[11]) -
            pMtx.m[6] * (pMtx.m[9] * pMtx.m[15] - pMtx.m[13] * pMtx.m[11]) +
            pMtx.m[7] * (pMtx.m[9] * pMtx.m[14] - pMtx.m[13] * pMtx.m[10])) -

            pMtx.m[1] * (pMtx.m[4] * (pMtx.m[10] * pMtx.m[15] - pMtx.m[14] * pMtx.m[11]) -
                pMtx.m[6] * (pMtx.m[8] * pMtx.m[15] - pMtx.m[12] * pMtx.m[11]) +
                pMtx.m[7] * (pMtx.m[8] * pMtx.m[14] - pMtx.m[12] * pMtx.m[10])) +

            pMtx.m[2] * (pMtx.m[4] * (pMtx.m[9] * pMtx.m[15] - pMtx.m[13] * pMtx.m[11]) -
                pMtx.m[5] * (pMtx.m[8] * pMtx.m[15] - pMtx.m[12] * pMtx.m[11]) +
                pMtx.m[7] * (pMtx.m[8] * pMtx.m[13] - pMtx.m[12] * pMtx.m[9])) -

            pMtx.m[3] * (pMtx.m[4] * (pMtx.m[9] * pMtx.m[14] - pMtx.m[13] * pMtx.m[10]) -
                pMtx.m[5] * (pMtx.m[8] * pMtx.m[14] - pMtx.m[12] * pMtx.m[10]) +
                pMtx.m[6] * (pMtx.m[8] * pMtx.m[13] - pMtx.m[12] * pMtx.m[9]));

        if (*determinant == 0.0f) {
            std::cerr << "Matrix is not invertible\n";
            return;
        }

        float invDet = 1.0f / *determinant;

        // Calculate cofactors and transpose of cofactors
        pResult->m[0] = invDet * (pMtx.m[5] * (pMtx.m[10] * pMtx.m[15] - pMtx.m[14] * pMtx.m[11]) -
            pMtx.m[6] * (pMtx.m[9] * pMtx.m[15] - pMtx.m[13] * pMtx.m[11]) +
            pMtx.m[7] * (pMtx.m[9] * pMtx.m[14] - pMtx.m[13] * pMtx.m[10]));

        pResult->m[1] = -invDet * (pMtx.m[1] * (pMtx.m[10] * pMtx.m[15] - pMtx.m[14] * pMtx.m[11]) -
            pMtx.m[2] * (pMtx.m[9] * pMtx.m[15] - pMtx.m[13] * pMtx.m[11]) +
            pMtx.m[3] * (pMtx.m[9] * pMtx.m[14] - pMtx.m[13] * pMtx.m[10]));

        pResult->m[2] = invDet * (pMtx.m[1] * (pMtx.m[6] * pMtx.m[15] - pMtx.m[14] * pMtx.m[7]) -
            pMtx.m[2] * (pMtx.m[5] * pMtx.m[15] - pMtx.m[13] * pMtx.m[7]) +
            pMtx.m[3] * (pMtx.m[5] * pMtx.m[14] - pMtx.m[13] * pMtx.m[6]));

        pResult->m[3] = -invDet * (pMtx.m[1] * (pMtx.m[6] * pMtx.m[11] - pMtx.m[10] * pMtx.m[7]) -
            pMtx.m[2] * (pMtx.m[5] * pMtx.m[11] - pMtx.m[9] * pMtx.m[7]) +
            pMtx.m[3] * (pMtx.m[5] * pMtx.m[10] - pMtx.m[9] * pMtx.m[6]));

        pResult->m[4] = -invDet * (pMtx.m[4] * (pMtx.m[10] * pMtx.m[15] - pMtx.m[14] * pMtx.m[11]) -
            pMtx.m[6] * (pMtx.m[8] * pMtx.m[15] - pMtx.m[12] * pMtx.m[11]) +
            pMtx.m[7] * (pMtx.m[8] * pMtx.m[14] - pMtx.m[12] * pMtx.m[10]));

        pResult->m[5] = invDet * (pMtx.m[0] * (pMtx.m[10] * pMtx.m[15] - pMtx.m[14] * pMtx.m[11]) -
            pMtx.m[2] * (pMtx.m[8] * pMtx.m[15] - pMtx.m[12] * pMtx.m[11]) +
            pMtx.m[3] * (pMtx.m[8] * pMtx.m[14] - pMtx.m[12] * pMtx.m[10]));

        pResult->m[6] = -invDet * (pMtx.m[0] * (pMtx.m[6] * pMtx.m[15] - pMtx.m[14] * pMtx.m[7]) -
            pMtx.m[2] * (pMtx.m[4] * pMtx.m[15] - pMtx.m[12] * pMtx.m[7]) +
            pMtx.m[3] * (pMtx.m[4] * pMtx.m[14] - pMtx.m[12] * pMtx.m[6]));

        pResult->m[7] = invDet * (pMtx.m[0] * (pMtx.m[6] * pMtx.m[11] - pMtx.m[10] * pMtx.m[7]) -
            pMtx.m[2] * (pMtx.m[4] * pMtx.m[11] - pMtx.m[8] * pMtx.m[7]) +
            pMtx.m[3] * (pMtx.m[4] * pMtx.m[10] - pMtx.m[8] * pMtx.m[6]));

        pResult->m[8] = invDet * (pMtx.m[4] * (pMtx.m[9] * pMtx.m[15] - pMtx.m[13] * pMtx.m[11]) -
            pMtx.m[5] * (pMtx.m[8] * pMtx.m[15] - pMtx.m[12] * pMtx.m[11]) +
            pMtx.m[7] * (pMtx.m[8] * pMtx.m[13] - pMtx.m[12] * pMtx.m[9]));

        pResult->m[9] = -invDet * (pMtx.m[0] * (pMtx.m[9] * pMtx.m[15] - pMtx.m[13] * pMtx.m[11]) -
            pMtx.m[1] * (pMtx.m[8] * pMtx.m[15] - pMtx.m[12] * pMtx.m[11]) +
            pMtx.m[3] * (pMtx.m[8] * pMtx.m[13] - pMtx.m[12] * pMtx.m[9]));

        pResult->m[10] = invDet * (pMtx.m[0] * (pMtx.m[5] * pMtx.m[15] - pMtx.m[13] * pMtx.m[7]) -
            pMtx.m[1] * (pMtx.m[4] * pMtx.m[15] - pMtx.m[12] * pMtx.m[7]) +
            pMtx.m[3] * (pMtx.m[4] * pMtx.m[13] - pMtx.m[12] * pMtx.m[5]));

        pResult->m[11] = -invDet * (pMtx.m[0] * (pMtx.m[5] * pMtx.m[11] - pMtx.m[9] * pMtx.m[7]) -
            pMtx.m[1] * (pMtx.m[4] * pMtx.m[11] - pMtx.m[8] * pMtx.m[7]) +
            pMtx.m[3] * (pMtx.m[4] * pMtx.m[9] - pMtx.m[8] * pMtx.m[5]));

        pResult->m[12] = -invDet * (pMtx.m[4] * (pMtx.m[9] * pMtx.m[14] - pMtx.m[13] * pMtx.m[10]) -
            pMtx.m[5] * (pMtx.m[8] * pMtx.m[14] - pMtx.m[12] * pMtx.m[10]) +
            pMtx.m[6] * (pMtx.m[8] * pMtx.m[13] - pMtx.m[12] * pMtx.m[9]));

        pResult->m[13] = invDet * (pMtx.m[0] * (pMtx.m[9] * pMtx.m[14] - pMtx.m[13] * pMtx.m[10]) -
            pMtx.m[1] * (pMtx.m[8] * pMtx.m[14] - pMtx.m[12] * pMtx.m[10]) +
            pMtx.m[2] * (pMtx.m[8] * pMtx.m[13] - pMtx.m[12] * pMtx.m[9]));

        pResult->m[14] = -invDet * (pMtx.m[0] * (pMtx.m[5] * pMtx.m[14] - pMtx.m[13] * pMtx.m[6]) -
            pMtx.m[1] * (pMtx.m[4] * pMtx.m[14] - pMtx.m[12] * pMtx.m[6]) +
            pMtx.m[2] * (pMtx.m[4] * pMtx.m[13] - pMtx.m[12] * pMtx.m[5]));

        pResult->m[15] = invDet * (pMtx.m[0] * (pMtx.m[5] * pMtx.m[10] - pMtx.m[9] * pMtx.m[6]) -
            pMtx.m[1] * (pMtx.m[4] * pMtx.m[10] - pMtx.m[8] * pMtx.m[6]) +
            pMtx.m[2] * (pMtx.m[4] * pMtx.m[9] - pMtx.m[8] * pMtx.m[5]));

        // to remove '-' from zero when printing
        for (int i = 0; i < 16; ++i) {
            if (pResult->m[i] == -0.0f) {
                pResult->m[i] = 0.0f;
            }
        }
    }

    /**************************************************************************/
    /*!
        \brief
        Prints the matrix 4x4 for testing purposes.
    */
    /**************************************************************************/
    std::string Matrix4x4::TestMat4x4() {
        // doing the tests here
        //std::cout << "---- can print matrix 4x4 stuff ----" << std::endl;

        std::string MatrixTestOutput = "";
        //std::cout << "---- testings for matrix3x3 ----" << std::endl;
        // Create an identity matrix and print it
        Matrix4x4 m0;
        Mtx44Identity(m0);
        //std::cout << "Identity Matrix: " << std::endl;
        MatrixTestOutput += "Identity Matrix: \n";
        for (int i = 0; i < 16; ++i) {
            std::cout << m0.m[i] << ((i + 1) % 4 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(m0.m[i]) + ((i + 1) % 4 == 0 ? "\n" : " ");
        }
        //std::cout << " " << std::endl;
        MatrixTestOutput += "\n";

        // Test Translation
        float translateX = 2.0f;
        float translateY = 3.0f;
        float translateZ = 1.0f;
        Matrix4x4 m1;
        Mtx44Translate(m1, translateX, translateY, translateZ);
        //std::cout << "Translation Matrix (2, 3): " << std::endl;
        MatrixTestOutput += "Translation Matrix (2, 3, 1): \n";

        for (int i = 0; i < 16; ++i) {
            std::cout << m1.m[i] << ((i + 1) % 4 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(m1.m[i]) + ((i + 1) % 4 == 0 ? "\n" : " ");
        }
        //std::cout << " " << std::endl;
        MatrixTestOutput += "\n";


        // Test Scale
        float scaleX = 1.5f;
        float scaleY = 0.5f;
        float scaleZ = 1.5f;
        Matrix4x4 scalem;
        Mtx44Scale(scalem, scaleX, scaleY, scaleZ);
        //std::cout << "Scaling Matrix (1.5, 0.5): " << std::endl;
        MatrixTestOutput += "Scaling Matrix (1.5, 0.5, 1.5): \n";
        for (int i = 0; i < 16; ++i) {
            std::cout << scalem.m[i] << ((i + 1) % 4 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(scalem.m[i]) + ((i + 1) % 4 == 0 ? "\n" : " ");

        }
        std::cout << " " << std::endl;
        MatrixTestOutput += "\n";


        // Test matrix multiplication
        // create two matrix
        Matrix4x4 multiply1(
            1, 2, 3, 4, 
            5, 6, 7, 8, 
            9, 1, 4, 5,
            1, 4, 5, 4
        );
        MatrixTestOutput += "multiply matrix 01\n";
        for (int i = 0; i < 16; ++i) {
            //std::cout << multiply1.m[i] << ((i + 1) % 4 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(multiply1.m[i]) + ((i + 1) % 4 == 0 ? "\n" : " ");
        }
        Matrix4x4 multiply2(
            9, 8, 7, 6, 
            5, 4, 3, 2, 
            1, 9, 8, 7,
            1, 4, 5, 4
        );
        MatrixTestOutput += "multiply matrix 02\n";
        for (int i = 0; i < 16; ++i) {
          //  std::cout << multiply2.m[i] << ((i + 1) % 4 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(multiply2.m[i]) + ((i + 1) % 4 == 0 ? "\n" : " ");
        }
        /*
        std::cout << "multiply matrix 02" << std::endl;
        std::cout << "9 8 7" << std::endl;
        //std::cout << "6 5 4" << std::endl;
        std::cout << "3 2 1" << std::endl;*/

        // multiplication
        Matrix4x4 result = multiply1 * multiply2;

        // Print the multiplication
        std::cout << "Result of m1 * m2:" << std::endl;
        MatrixTestOutput += "Result of m1 * m2\n";

        for (int i = 0; i < 16; ++i) {
            //std::cout << result.m[i] << ((i + 1) % 4 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(result.m[i]) + ((i + 1) % 4 == 0 ? "\n" : " ");
        }
        MatrixTestOutput += "\n";
        //std::cout << " " << std::endl;

        // Test rotation in Radians
        float angleRad = 90.0f * PIOVER180;
        Matrix4x4 mRad;
        Mtx44RotRad(mRad, angleRad);
        std::cout << "Rotation Matrix (90 degrees in radians): " << std::endl;
        MatrixTestOutput += "Rotation Matrix (90 degrees in radians): \n";
        for (int i = 0; i < 16; ++i) {
            std::cout << mRad.m[i] << ((i + 1) % 4 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(mRad.m[i]) + ((i + 1) % 4 == 0 ? "\n" : " ");

        }
        std::cout << " " << std::endl;
        MatrixTestOutput += "\n";


        // Test rotation in degree
        // testing 45degree
        /*float angledegree1 = 45.0f;
        Matrix4x4 m3;
        Mtx44RotDeg(m3, angledegree1);
        std::cout << "Rotation Matrix (45 degrees in degrees): " << std::endl;
        MatrixTestOutput += "Rotation Matrix (45 degrees in degrees):\n";

        for (int i = 0; i < 16; ++i) {
            std::cout << m3.m[i] << ((i + 1) % 4 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(m3.m[i]) + ((i + 1) % 4 == 0 ? "\n" : " ");
        }
        std::cout << " " << std::endl;
        MatrixTestOutput += "\n";*/


        // testing 90degree
        float angledegree2 = 45.0f;
        Matrix4x4 mdeg;
        Mtx44RotDeg(mdeg, angledegree2);
        std::cout << "Rotation Matrix (45 degrees in degrees): " << std::endl;
        MatrixTestOutput += "Rotation Matrix (45 degrees in degrees):\n";

        for (int i = 0; i < 16; ++i) {
            MatrixTestOutput += std::to_string(mdeg.m[i]) + ((i + 1) % 4 == 0 ? "\n" : " ");

        }
        MatrixTestOutput += "\n";

        // Test Transpose
        Matrix4x4 transposeResult;
        Mtx44Transpose(transposeResult, mdeg);
        std::cout << "Transpose of Rotation Matrix: " << std::endl;
        MatrixTestOutput += "Transpose of Rotation Matrix:\n";

        for (int i = 0; i < 16; ++i) {
            std::cout << transposeResult.m[i] << ((i + 1) % 4 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(transposeResult.m[i]) + ((i + 1) % 4 == 0 ? "\n" : " ");

        }
        std::cout << " " << std::endl;
        MatrixTestOutput += "\n";

        // Test Inverse
        Matrix4x4 inverseResult;
        float determinant;
        Mtx44Inverse(&inverseResult, &determinant, mRad);
        if (determinant != 0) {
            std::cout << "Inverse of Rotation Matrix: " << std::endl;
            MatrixTestOutput += "Inverse of Rotation Matrix:\n";                                                   

            for (int i = 0; i < 16; ++i) {
                std::cout << inverseResult.m[i] << ((i + 1) % 4 == 0 ? "\n" : " ");
                MatrixTestOutput += std::to_string(inverseResult.m[i]) + ((i + 1) % 4 == 0 ? "\n" : " ");

            }
        }
        else {
            std::cout << "Matrix is not invertible" << std::endl;
            MatrixTestOutput += "Matrix is not invertible:\n";

        }
        std::cout << "\n" << std::endl;
        MatrixTestOutput += " ";
        MatrixTestOutput += "---- Matrix tests completed ----\n";
        std::cout << "---- matrix tests completed ----" << std::endl;
        return MatrixTestOutput;
        
    }


} // end namespace
