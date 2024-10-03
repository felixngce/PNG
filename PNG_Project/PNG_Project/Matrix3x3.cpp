/*!************************************************************************
\file   Matrix3x3.cpp
\author Yu XiaoTing, xiaoting.yu, 2301512
\para xiaoting.yu@digipen.edu
\date   01/10/2024

\brief
This file defines the matrix3x3 class

The functions consist of:
- Matrix3x3()
constructor

- Matrix3x3(const float* pArr)
constructor

- Matrix3x3
Constructor that initializes matrix with individual values.

- Matrix3x3::operator=
Assignment operator to copy values from another matrix.

- Matrix3x3::operator*=
Multiplication assignment operator to multiply two
matrices and assign the result to this matrix.

- operator*
Multiplication operator to multiply two matrices and return the result.

- Mtx33Identity
Sets the given matrix to the identity matrix.

- Mtx33Translate
Creates a translation matrix that moves points by a specified amount in x and y.

- Mtx33Scale
Creates a scaling matrix that scales points by a specified amount in x and y

- Mtx33RotRad
Creates a rotation matrix for a specified angle in radians.

- Mtx33RotDeg
Creates a rotation matrix for a specified angle in degrees.

- Mtx33Transpose
Calculates the transpose of the given matrix.

- Mtx33Inverse
Calculates the inverse of the given matrix and its determinant.

- TestMyMath()
Prints the matrix to a string for testing purposes.

Copyright (C) 2024 DigiPen Institute of Technology.
Reproduction or disclosure of this file or its contents without the
prior written consent of DigiPen Institute of Technology is prohibited
**************************************************************************/

// include files
#include "Matrix3x3.h"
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


namespace png
{
    /**************************************************************************/
    /*!
        \brief
        Default constructor that initializes matrix to zero.
    */
    /**************************************************************************/
    Matrix3x3::Matrix3x3() : m{ 0.0f }, m2{ {0.0f} } {}

    /**************************************************************************/
    /*!
        \brief
        Constructor that initializes matrix with values from a given array.

        \param pArr
        Pointer to an array of 9 floats representing matrix elements.
    */
    /**************************************************************************/
    Matrix3x3::Matrix3x3(const float* pArr) : m2{ 0.0f } {
        for (int i = 0; i < 9; ++i) {
            m[i] = pArr[i];
        }
    }

    /**************************************************************************/
    /*!
        \brief
        Constructor that initializes matrix with individual values.

        \param _00, _01, _02, _10, _11, _12, _20, _21, _22
        Individual float values representing each element in the matrix.
    */
    /**************************************************************************/
    Matrix3x3::Matrix3x3(float _00, float _01, float _02,
        float _10, float _11, float _12,
        float _20, float _21, float _22) : m2{ 0.0f } {
        m[0] = _00; m[1] = _01; m[2] = _02;
        m[3] = _10; m[4] = _11; m[5] = _12;
        m[6] = _20; m[7] = _21; m[8] = _22;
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
    Matrix3x3& Matrix3x3::operator=(const Matrix3x3& rhs) {
        if (this != &rhs) {
            for (int i = 0; i < 9; ++i) {
                m[i] = rhs.m[i];
            }
        }
        return *this;
    }

    /**************************************************************************/
    /*!
        \brief
        Multiplication assignment operator to multiply two 
        matrices and assign the result to this matrix.

        \param rhs
        The matrix to multiply with.

        \return
        A reference to this matrix after multiplication.
    */
    /**************************************************************************/
    Matrix3x3& Matrix3x3::operator*=(const Matrix3x3& rhs) {
        Matrix3x3 tmp;

        tmp.m[0] = m[0] * rhs.m[0] + m[1] * rhs.m[3] + m[2] * rhs.m[6];
        tmp.m[1] = m[0] * rhs.m[1] + m[1] * rhs.m[4] + m[2] * rhs.m[7];
        tmp.m[2] = m[0] * rhs.m[2] + m[1] * rhs.m[5] + m[2] * rhs.m[8];

        tmp.m[3] = m[3] * rhs.m[0] + m[4] * rhs.m[3] + m[5] * rhs.m[6];
        tmp.m[4] = m[3] * rhs.m[1] + m[4] * rhs.m[4] + m[5] * rhs.m[7];
        tmp.m[5] = m[3] * rhs.m[2] + m[4] * rhs.m[5] + m[5] * rhs.m[8];

        tmp.m[6] = m[6] * rhs.m[0] + m[7] * rhs.m[3] + m[8] * rhs.m[6];
        tmp.m[7] = m[6] * rhs.m[1] + m[7] * rhs.m[4] + m[8] * rhs.m[7];
        tmp.m[8] = m[6] * rhs.m[2] + m[7] * rhs.m[5] + m[8] * rhs.m[8];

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
    Matrix3x3 operator*(const Matrix3x3& lhs, const Matrix3x3& rhs) {
        Matrix3x3 result;
        result.m[0] = lhs.m[0] * rhs.m[0] + lhs.m[1] * rhs.m[3] + lhs.m[2] * rhs.m[6];
        result.m[1] = lhs.m[0] * rhs.m[1] + lhs.m[1] * rhs.m[4] + lhs.m[2] * rhs.m[7];
        result.m[2] = lhs.m[0] * rhs.m[2] + lhs.m[1] * rhs.m[5] + lhs.m[2] * rhs.m[8];

        result.m[3] = lhs.m[3] * rhs.m[0] + lhs.m[4] * rhs.m[3] + lhs.m[5] * rhs.m[6];
        result.m[4] = lhs.m[3] * rhs.m[1] + lhs.m[4] * rhs.m[4] + lhs.m[5] * rhs.m[7];
        result.m[5] = lhs.m[3] * rhs.m[2] + lhs.m[4] * rhs.m[5] + lhs.m[5] * rhs.m[8];

        result.m[6] = lhs.m[6] * rhs.m[0] + lhs.m[7] * rhs.m[3] + lhs.m[8] * rhs.m[6];
        result.m[7] = lhs.m[6] * rhs.m[1] + lhs.m[7] * rhs.m[4] + lhs.m[8] * rhs.m[7];
        result.m[8] = lhs.m[6] * rhs.m[2] + lhs.m[7] * rhs.m[5] + lhs.m[8] * rhs.m[8];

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
    void Matrix3x3::Mtx33Identity(Matrix3x3& pResult) {
        pResult.m[0] = 1.0f; pResult.m[1] = 0.0f; pResult.m[2] = 0.0f;
        pResult.m[3] = 0.0f; pResult.m[4] = 1.0f; pResult.m[5] = 0.0f;
        pResult.m[6] = 0.0f; pResult.m[7] = 0.0f; pResult.m[8] = 1.0f;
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
    void Matrix3x3::Mtx33Translate(Matrix3x3& pResult, float x, float y) {
        Mtx33Identity(pResult);
        pResult.m[2] = x;
        pResult.m[5] = y;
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
    */
    /**************************************************************************/
    void Matrix3x3::Mtx33Scale(Matrix3x3& pResult, float x, float y) {
        Mtx33Identity(pResult);
        pResult.m[0] = x;
        pResult.m[4] = y;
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
    void Matrix3x3::Mtx33RotRad(Matrix3x3& pResult, float angle) {
        float cosA = cos(angle);
        float sinA = sin(angle);

        if (fabs(cosA) < epsilon) {
            cosA = 0.0;
        }
        if (fabs(sinA) < epsilon) {
            sinA = 0.0;
        }

        pResult.m[0] = cosA;  pResult.m[1] = -sinA; pResult.m[2] = 0.0f;
        pResult.m[3] = sinA;  pResult.m[4] = cosA;  pResult.m[5] = 0.0f;
        pResult.m[6] = 0.0f;  pResult.m[7] = 0.0f;  pResult.m[8] = 1.0f;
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
    void Matrix3x3::Mtx33RotDeg(Matrix3x3& pResult, float angle) {
        Mtx33RotRad(pResult, angle * PIOVER180);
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
    void Matrix3x3::Mtx33Transpose(Matrix3x3& pResult, const Matrix3x3& pMtx) {
        pResult.m[0] = pMtx.m[0]; pResult.m[1] = pMtx.m[3]; pResult.m[2] = pMtx.m[6];
        pResult.m[3] = pMtx.m[1]; pResult.m[4] = pMtx.m[4]; pResult.m[5] = pMtx.m[7];
        pResult.m[6] = pMtx.m[2]; pResult.m[7] = pMtx.m[5]; pResult.m[8] = pMtx.m[8];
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
    void Matrix3x3::Mtx33Inverse(Matrix3x3* pResult, float* determinant, const Matrix3x3& pMtx) {
        // Compute determinant
        *determinant = pMtx.m[0] * (pMtx.m[4] * pMtx.m[8] - pMtx.m[7] * pMtx.m[5]) -
            pMtx.m[1] * (pMtx.m[3] * pMtx.m[8] - pMtx.m[6] * pMtx.m[5]) +
            pMtx.m[2] * (pMtx.m[3] * pMtx.m[7] - pMtx.m[6] * pMtx.m[4]);

        if (*determinant == 0.0f) {
            std::cerr << "Matrix is not invertible\n";
            return;
        }

        float invDet = 1.0f / *determinant;

        pResult->m[0] = invDet * (pMtx.m[4] * pMtx.m[8] - pMtx.m[7] * pMtx.m[5]);
        pResult->m[1] = -invDet * (pMtx.m[1] * pMtx.m[8] - pMtx.m[7] * pMtx.m[2]);
        pResult->m[2] = invDet * (pMtx.m[1] * pMtx.m[5] - pMtx.m[4] * pMtx.m[2]);

        pResult->m[3] = -invDet * (pMtx.m[3] * pMtx.m[8] - pMtx.m[6] * pMtx.m[5]);
        pResult->m[4] = invDet * (pMtx.m[0] * pMtx.m[8] - pMtx.m[6] * pMtx.m[2]);
        pResult->m[5] = -invDet * (pMtx.m[0] * pMtx.m[5] - pMtx.m[3] * pMtx.m[2]);

        pResult->m[6] = invDet * (pMtx.m[3] * pMtx.m[7] - pMtx.m[6] * pMtx.m[4]);
        pResult->m[7] = -invDet * (pMtx.m[0] * pMtx.m[7] - pMtx.m[6] * pMtx.m[1]);
        pResult->m[8] = invDet * (pMtx.m[0] * pMtx.m[4] - pMtx.m[3] * pMtx.m[1]);

        // to remove '-' from zero when printing
        for (int i = 0; i < 9; ++i) {
            if (pResult->m[i] == 0.0f) {
                pResult->m[i] = 0.0f;
            }
        }
    }


    /**************************************************************************/
    /*!
        \brief
        Prints the matrix to a string for testing purposes.

        \return
        A string representation of the matrix for debugging.
    */
    /**************************************************************************/
    std::string Matrix3x3::TestMyMath() {
        std::string MatrixTestOutput = "";
        //std::cout << "---- testings for matrix3x3 ----" << std::endl;
        MatrixTestOutput = "---- testings for matrix3x3 ----\n";
        // Create an identity matrix and print it
        Matrix3x3 m0;
        Mtx33Identity(m0);
        //std::cout << "Identity Matrix: " << std::endl;
        MatrixTestOutput += "Identity Matrix: \n";
        for (int i = 0; i < 9; ++i) {
            std::cout << m0.m[i] << ((i + 1) % 3 == 0 ? "\n" : " ");
            MatrixTestOutput +=  std::to_string(m0.m[i]) + ((i + 1) % 3 == 0 ? "\n" : " ");
        }
        //std::cout << " " << std::endl;
        MatrixTestOutput += "\n";

        // Test Translation
        float translateX = 2.0f;
        float translateY = 3.0f;
        Matrix3x3 m1;
        Mtx33Translate(m1, translateX, translateY);
        //std::cout << "Translation Matrix (2, 3): " << std::endl;
        MatrixTestOutput += "Translation Matrix (2, 3): \n";

        for (int i = 0; i < 9; ++i) {
            std::cout << m1.m[i] << ((i + 1) % 3 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(m1.m[i]) + ((i + 1) % 3 == 0 ? "\n" : " ");
        }
        //std::cout << " " << std::endl;
        MatrixTestOutput += "\n";


        // Test Scale
        float scaleX = 1.5f;
        float scaleY = 0.5f;
        Matrix3x3 scalem;
        Mtx33Scale(scalem, scaleX, scaleY);
        //std::cout << "Scaling Matrix (1.5, 0.5): " << std::endl;
        MatrixTestOutput += "Scaling Matrix (1.5, 0.5): \n";
        for (int i = 0; i < 9; ++i) {
            std::cout << scalem.m[i] << ((i + 1) % 3 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(scalem.m[i]) + ((i + 1) % 3 == 0 ? "\n" : " ");

        }
        std::cout << " " << std::endl;
        MatrixTestOutput += "\n";


        // Test matrix multiplication
        // create two matrix
        Matrix3x3 multiply1(1, 2, 3,
                            4, 5, 6,
                            7, 8, 9);
        MatrixTestOutput += "multiply matrix 01\n1 2 3\n4 5 6\n7 8 9\n";
        std::cout << "multiply matrix 01" << std::endl;
        std::cout << "1 2 3" << std::endl;
        std::cout << "4 5 6" << std::endl;
        std::cout << "7 8 9" << std::endl;

        Matrix3x3 multiply2(9, 8, 7,
                            6, 5, 4,
                            3, 2, 1);
        MatrixTestOutput += "multiply matrix 02\n9 8 7\n6 5 4\n3 2 1\n";
        std::cout << "multiply matrix 02" << std::endl;
        std::cout << "9 8 7" << std::endl;
        std::cout << "6 5 4" << std::endl;
        std::cout << "3 2 1" << std::endl;

        // multiplication
        Matrix3x3 result = multiply1 * multiply2;

        // Print the multiplication
        std::cout << "Result of m1 * m2:" << std::endl;
        MatrixTestOutput += "Result of m1 * m2\n";

        for (int i = 0; i < 9; ++i) {
            std::cout << result.m[i] << ((i + 1) % 3 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(result.m[i]) + ((i + 1) % 3 == 0 ? "\n" : " ");

        }
        MatrixTestOutput += "\n";
        std::cout << " " << std::endl;

        // Test rotation in Radians
        float angleRad = 90.0f * PIOVER180;
        Matrix3x3 mRad;
        Mtx33RotRad(mRad, angleRad);
        std::cout << "Rotation Matrix (90 degrees in radians): " << std::endl;
        MatrixTestOutput += "Rotation Matrix (90 degrees in radians): \n";
        for (int i = 0; i < 9; ++i) {
            std::cout << mRad.m[i] << ((i + 1) % 3 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(mRad.m[i]) + ((i + 1) % 3 == 0 ? "\n" : " ");

        }
        std::cout << " " << std::endl;
        MatrixTestOutput += "\n";


        // Test rotation in degree
        // testing 45degree
        float angledegree1 = 45.0f;
        Matrix3x3 m3;
        Mtx33RotDeg(m3, angledegree1);
        std::cout << "Rotation Matrix (45 degrees in degrees): " << std::endl;
        MatrixTestOutput += "Rotation Matrix (45 degrees in degrees):\n";

        for (int i = 0; i < 9; ++i) {
            std::cout << m3.m[i] << ((i + 1) % 3 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(m3.m[i]) + ((i + 1) % 3 == 0 ? "\n" : " ");
        }
        std::cout << " " << std::endl;
        MatrixTestOutput += "\n";


        // testing 90degree
        float angledegree2 = 90.0f;
        Matrix3x3 mdeg;
        Mtx33RotDeg(mdeg, angledegree2);
        std::cout << "Rotation Matrix (90 degrees in degrees): " << std::endl;
        MatrixTestOutput += "Rotation Matrix (90 degrees in degrees):\n";

        for (int i = 0; i < 9; ++i) {
            std::cout << mdeg.m[i] << ((i + 1) % 3 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(mdeg.m[i]) + ((i + 1) % 3 == 0 ? "\n" : " ");

        }
        std::cout << " " << std::endl;
        MatrixTestOutput += "\n";

        // Test Transpose
        Matrix3x3 transposeResult;
        Mtx33Transpose(transposeResult, mdeg);
        std::cout << "Transpose of Rotation Matrix: " << std::endl;
        MatrixTestOutput += "Transpose of Rotation Matrix:\n";

        for (int i = 0; i < 9; ++i) {
            std::cout << transposeResult.m[i] << ((i + 1) % 3 == 0 ? "\n" : " ");
            MatrixTestOutput += std::to_string(transposeResult.m[i]) + ((i + 1) % 3 == 0 ? "\n" : " ");

        }
        std::cout << " " << std::endl;
        MatrixTestOutput += "\n";

        // Test Inverse
        Matrix3x3 inverseResult;
        float determinant;
        Mtx33Inverse(&inverseResult, &determinant, m3);
        if (determinant != 0) {
            std::cout << "Inverse of Rotation Matrix: " << std::endl;
            MatrixTestOutput += "Inverse of Rotation Matrix:\n";

            for (int i = 0; i < 9; ++i) {
                std::cout << inverseResult.m[i] << ((i + 1) % 3 == 0 ? "\n" : " ");
                MatrixTestOutput += std::to_string(inverseResult.m[i]) + ((i + 1) % 3 == 0 ? "\n" : " ");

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

} // end namespace png
