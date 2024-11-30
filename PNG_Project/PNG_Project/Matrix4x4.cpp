/*!************************************************************************
\file   Matrix4x4.cpp
\author Yu XiaoTing, xiaoting.yu, 2301512
\para   xiaoting.yu@digipen.edu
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
#include "Debug.h"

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
            Creates a translation matrix that moves points by a specified amount in x and y.

            \param pResult
            Reference to the matrix that will store the translation matrix.

            \param x
            The amount of translation along the x-axis.

            \param y
            The amount of translation along the y-axis.
        */
	/**************************************************************************/
    void Matrix4x4::convertToGLM(const Matrix4x4& customMatrix, glm::mat4& glmMatrix) {
        // GLM is column-major, so we need to rearrange the data accordingly

        glmMatrix[0][0] = customMatrix.m[0];   // First column
        glmMatrix[1][0] = customMatrix.m[4];
        glmMatrix[2][0] = customMatrix.m[8];
        glmMatrix[3][0] = customMatrix.m[12];

        glmMatrix[0][1] = customMatrix.m[1];   // Second column
        glmMatrix[1][1] = customMatrix.m[5];
        glmMatrix[2][1] = customMatrix.m[9];
        glmMatrix[3][1] = customMatrix.m[13];

        glmMatrix[0][2] = customMatrix.m[2];   // Third column
        glmMatrix[1][2] = customMatrix.m[6];
        glmMatrix[2][2] = customMatrix.m[10];
        glmMatrix[3][2] = customMatrix.m[14];

        glmMatrix[0][3] = customMatrix.m[3];   // Fourth column (translation)
        glmMatrix[1][3] = customMatrix.m[7];
        glmMatrix[2][3] = customMatrix.m[11];
        glmMatrix[3][3] = customMatrix.m[15];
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
            //std::cerr << "Matrix is not invertible\n";
            pngDebug::output("Matrix is not invertible\n");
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


} // end namespace
