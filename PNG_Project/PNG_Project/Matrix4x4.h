#pragma once

// file headers
#include <iostream>
#include "Vector2D.h"

namespace png {

    class Matrix4x4 {
    public:
        float m[16];

        Matrix4x4();
        Matrix4x4(const float* pArr);
        Matrix4x4(float _00, float _01, float _02, float _03,
            float _10, float _11, float _12, float _13,
            float _20, float _21, float _22, float _23,
            float _30, float _31, float _32, float _33);

        Matrix4x4& operator=(const Matrix4x4& rhs);
        Matrix4x4& operator*=(const Matrix4x4& rhs);
        friend Matrix4x4 operator*(const Matrix4x4& lhs, const Matrix4x4& rhs);

        static void Mtx44Identity(Matrix4x4& pResult);
        static void Mtx44Translate(Matrix4x4& pResult, float x, float y, float z);
        static void Mtx44Scale(Matrix4x4& pResult, float x, float y, float z);
        static void Mtx44RotRad(Matrix4x4& pResult, float angle, float x, float y, float z);
        static void Mtx44RotDeg(Matrix4x4& pResult, float angle, float x, float y, float z);
        static void Mtx44Transpose(Matrix4x4& pResult, const Matrix4x4& pMtx);
        static void Mtx44Inverse(Matrix4x4* pResult, float* determinant, const Matrix4x4& pMtx);

        void TestMat4x4();

    };
}