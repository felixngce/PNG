#pragma once
/*!************************************************************************
\file   Matrix4x4.h
\author Yu XiaoTing, xiaoting.yu, 2301512
\para   xiaoting.yu@digipen.edu
\date   01/10/2024

\brief
This file declares the matrix4x4 class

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

// file headers
#include <iostream>
#include "Vector2D.h"
#include <string>
#include "GraphicsInclude.h"
namespace png {

    class Matrix4x4 {
    public:
        float m[16]; // array representing 4x4 matrix

        /**************************************************************************/
        /*!
            \brief
            Default constructor that initializes matrix to zero.
        */
        /**************************************************************************/
        Matrix4x4();

        /**************************************************************************/
        /*!
            \brief
            Constructor that initializes matrix with values from a given array.

            \param pArr
            Pointer to an array of 16 floats representing matrix elements.
        */
        /**************************************************************************/
        Matrix4x4(const float* pArr);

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
        Matrix4x4(float _00, float _01, float _02, float _03,
            float _10, float _11, float _12, float _13,
            float _20, float _21, float _22, float _23,
            float _30, float _31, float _32, float _33);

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
        Matrix4x4& operator=(const Matrix4x4& rhs);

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
        Matrix4x4& operator*=(const Matrix4x4& rhs);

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
        friend Matrix4x4 operator*(const Matrix4x4& lhs, const Matrix4x4& rhs);

        /**************************************************************************/
        /*!
            \brief
            Converts the 4x4Matrix to a glm::mat4 matrix for graphics.

            \param customMatrix
            Reference to the matrix to be converted to a glm::mat4.

            \param glmMatrix
            Reference to the matrix that is being converted

        */
        /**************************************************************************/
        static void convertToGLM(const Matrix4x4& customMatrix, glm::mat4& glmMatrix);

        /**************************************************************************/
        /*!
            \brief
            Sets the given matrix to the identity matrix.

            \param pResult
            Reference to the matrix that will be set to identity.
        */
        /**************************************************************************/
        static void Mtx44Identity(Matrix4x4& pResult);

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
        static void Mtx44Translate(Matrix4x4& pResult, float x, float y, float z);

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
        static void Mtx44Scale(Matrix4x4& pResult, float x, float y, float z);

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
        static void Mtx44RotRad(Matrix4x4& pResult, float angle);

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
        static void Mtx44RotDeg(Matrix4x4& pResult, float angle);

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
        static void Mtx44Transpose(Matrix4x4& pResult, const Matrix4x4& pMtx);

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
        static void Mtx44Inverse(Matrix4x4* pResult, float* determinant, const Matrix4x4& pMtx);

        bool operator==(const Matrix4x4& other) const;
    };
}
