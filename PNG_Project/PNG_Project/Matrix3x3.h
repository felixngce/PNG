#pragma once
/*!************************************************************************
\file   Matrix3x3.h
\author Yu XiaoTing, xiaoting.yu, 2301512
\para xiaoting.yu@digipen.edu
\date   01/10/2024

\brief
This file declares the matrix3x3 class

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

// file headers
#include <iostream>
#include <string>
#include "Vector2D.h"
#include "GraphicsInclude.h"

namespace png {

    class Matrix3x3 {
    public:
        // Matrix data
        float m[9];     // 1D array representing 3x3 matrix
        float m2[3][3]; // 2D array representation

        /**************************************************************************/
        /*!
            \brief
            Default constructor that initializes matrix to zero.
        */
        /**************************************************************************/
        Matrix3x3();

        /**************************************************************************/
        /*!
            \brief
            Constructor that initializes matrix with values from a given array.

            \param pArr
            Pointer to an array of 9 floats representing matrix elements.
        */
        /**************************************************************************/
        Matrix3x3(const float* pArr);

        /**************************************************************************/
        /*!
            \brief
            Constructor that initializes matrix with individual values.

            \param _00, _01, _02, _10, _11, _12, _20, _21, _22
            Individual float values representing each element in the matrix.
        */
        /**************************************************************************/
        Matrix3x3(float _00, float _01, float _02,
                  float _10, float _11, float _12,
                  float _20, float _21, float _22);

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
        Matrix3x3& operator=(const Matrix3x3& rhs);

        /**************************************************************************/
        /*!
            \brief
            Multiplication assignment operator to multiply two matrices and 
            assign the result to this matrix.

            \param rhs
            The matrix to multiply with.

            \return
            A reference to this matrix after multiplication.
        */
        /**************************************************************************/
        Matrix3x3& operator*=(const Matrix3x3& rhs);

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
        friend Matrix3x3 operator*(const Matrix3x3& lhs, const Matrix3x3& rhs);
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
        static void convertToGLM(const Matrix3x3& customMatrix, glm::mat3& glmMatrix);


        /**************************************************************************/
        /*!
            \brief
            Sets the given matrix to the identity matrix.

            \param pResult
            Reference to the matrix that will be set to identity.
        */
        /**************************************************************************/
        static void Mtx33Identity(Matrix3x3& pResult);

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
        static void Mtx33Translate(Matrix3x3& pResult, float x, float y);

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
        static void Mtx33Scale(Matrix3x3& pResult, float x, float y);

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
        static void Mtx33RotRad(Matrix3x3& pResult, float angle);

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
        static void Mtx33RotDeg(Matrix3x3& pResult, float angle);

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
        static void Mtx33Transpose(Matrix3x3& pResult, const Matrix3x3& pMtx);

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
        static void Mtx33Inverse(Matrix3x3* pResult, float* determinant, const Matrix3x3& pMtx);
    };
}
