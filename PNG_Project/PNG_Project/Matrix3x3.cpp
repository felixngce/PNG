
// include files
//#include "Maths.h"
#include "Matrix3x3.h"

#include <math.h>
#include <iostream>


// include the main.h

// for rad
#define PIOVER180	0.0174532925199432f

/*
TODOS:

@xiaoting
MATRIX 3x3 4x4:
constructor,
multiply assignment and operator,
identity matrix,
(transformation): translate, scale, rotate radian mode, rotate degree
transpose
inverse


*/


// rmb testing to output


namespace png
{
	Matrix3x3::Matrix3x3() {
		// Initialize the matrix elements here
	}

	// initialize
	/*class mat3x3 {
	public:

	};*/
	
	// printing function for testing my matrix3x3
	void Matrix3x3::TestMyMath() {
		std::cout << "try math printing for mat3x3" << std::endl;
	}

	//// constructor for mat3x3 class to initialise the matrix from an array
	//Matrix3x3::Matrix3x3(const float* pArr)
	//{
	//// iterate through all the elements in m, and
	//// copy the element from pArr to m.
	//	for (int i = 0; i < 9; ++i)
	//	{
	//		m[i] = pArr[i];
	//	}

	//}

	/**************************************************************************/
	/*!
		This function is a constructor for Matrix3x3 class that initialises
		the matrix with individual values.

	*/
	/**************************************************************************/
	//Matrix3x3::Matrix3x3(float _00, float _01, float _02,
	//	float _10, float _11, float _12,
	//	float _20, float _21, float _22)
	//{
	//	// assign the values to each row and column respectively
	//	m[0] = _00, m[1] = _01, m[2] = _02;
	//	m[3] = _10, m[4] = _11, m[5] = _12;
	//	m[6] = _20, m[7] = _21, m[8] = _22;
	//}

	///**************************************************************************/
	///*!
	//	This function is an assignment operator for Matrix3x3 class
	//*/
	///**************************************************************************/
	//Matrix3x3& Matrix3x3::operator=(const Matrix3x3& rhs)
	//{
	//	if (this != &rhs)
	//	{
	//		for (int i = 0; i < 9; ++i)
	//		{
	//			m[i] = rhs.m[i];
	//		}
	//	}
	//	return *this;
	//}

	///**************************************************************************/
	///*!
	//	This function is a multiplication assignment operator for Matrix3x3 class
	// */
	// /**************************************************************************/
	//Matrix3x3& Matrix3x3::operator *= (const Matrix3x3& rhs)
	//{

	//	Matrix3x3 tmp;

	//	tmp.m00 = m00 * rhs.m00 + m01 * rhs.m10 + m02 * rhs.m20;
	//	tmp.m01 = m00 * rhs.m01 + m01 * rhs.m11 + m02 * rhs.m21;
	//	tmp.m02 = m00 * rhs.m02 + m01 * rhs.m12 + m02 * rhs.m22;

	//	tmp.m10 = m10 * rhs.m00 + m11 * rhs.m10 + m12 * rhs.m20;
	//	tmp.m11 = m10 * rhs.m01 + m11 * rhs.m11 + m12 * rhs.m21;
	//	tmp.m12 = m10 * rhs.m02 + m11 * rhs.m12 + m12 * rhs.m22;

	//	tmp.m20 = m20 * rhs.m00 + m21 * rhs.m10 + m22 * rhs.m20;
	//	tmp.m21 = m20 * rhs.m01 + m21 * rhs.m11 + m22 * rhs.m21;
	//	tmp.m22 = m20 * rhs.m02 + m21 * rhs.m12 + m22 * rhs.m22;

	//	*this = tmp;
	//	return *this;
	//}

	///**************************************************************************/
	///*!
	//	This function is a multiplication operator for Matrix3x3 class
	// */
	// /**************************************************************************/
	//Matrix3x3 operator * (const Matrix3x3& lhs, const Matrix3x3& rhs)
	//{
	//	Matrix3x3 final;

	//	final.m00 = lhs.m00 * rhs.m00 + lhs.m01 * rhs.m10 + lhs.m02 * rhs.m20;
	//	final.m01 = lhs.m00 * rhs.m01 + lhs.m01 * rhs.m11 + lhs.m02 * rhs.m21;
	//	final.m02 = lhs.m00 * rhs.m02 + lhs.m01 * rhs.m12 + lhs.m02 * rhs.m22;

	//	final.m10 = lhs.m10 * rhs.m00 + lhs.m11 * rhs.m10 + lhs.m12 * rhs.m20;
	//	final.m11 = lhs.m10 * rhs.m01 + lhs.m11 * rhs.m11 + lhs.m12 * rhs.m21;
	//	final.m12 = lhs.m10 * rhs.m02 + lhs.m11 * rhs.m12 + lhs.m12 * rhs.m22;

	//	final.m20 = lhs.m20 * rhs.m00 + lhs.m21 * rhs.m10 + lhs.m22 * rhs.m20;
	//	final.m21 = lhs.m20 * rhs.m01 + lhs.m21 * rhs.m11 + lhs.m22 * rhs.m21;
	//	final.m22 = lhs.m20 * rhs.m02 + lhs.m21 * rhs.m12 + lhs.m22 * rhs.m22;

	//	return final;
	//}

	///**************************************************************************/
	///*!
	//	This function multiplies the matrix pMtx with the vector rhs
	//	and returns the result as a vector
	// */
	// /**************************************************************************/
	//Vector2D operator * (const Matrix3x3& lhs, const Vector2D& rhs)
	//{
	//	Vector2D ans;

	//	ans.x = lhs.m00 * rhs.x + lhs.m01 * rhs.y + lhs.m02;
	//	ans.y = lhs.m10 * rhs.x + lhs.m11 * rhs.y + lhs.m12;

	//	return ans;
	//}

	///**************************************************************************/
	///*!
	//	This function sets the matrix pResult to the identity matrix
	// */
	// /**************************************************************************/
	//void Mtx33Identity(Matrix3x3& pResult)
	//{
	//	/*
	//	1 0 0
	//	0 1 0
	//	0 0 1
	//	*/
	//	// set diagonal to 1.0f

	//	pResult.m00 = 1.0f; pResult.m01 = 0.0f; pResult.m02 = 0.0f;
	//	pResult.m10 = 0.0f; pResult.m11 = 1.0f; pResult.m12 = 0.0f;
	//	pResult.m20 = 0.0f; pResult.m21 = 0.0f; pResult.m22 = 1.0f;
	//}

	///**************************************************************************/
	///*!
	//	This function creates a translation matrix from x & y
	//	and saves it in pResult
	// */
	// /**************************************************************************/
	//void Mtx33Translate(Matrix3x3& pResult, float x, float y)
	//{
	//	// change m02 and m12 to x and y respectively
	//	Mtx33Identity(pResult);
	//	pResult.m02 = x;
	//	pResult.m12 = y;
	//}

	///**************************************************************************/
	///*!
	//	This function creates a scaling matrix from x & y
	//	and saves it in pResult
	// */
	// /**************************************************************************/
	//void Mtx33Scale(Matrix3x3& pResult, float x, float y)
	//{
	//	// change m00 and m11 to x and y respectively
	//	Mtx33Identity(pResult);
	//	pResult.m00 = x;
	//	pResult.m11 = y;
	//}

	///**************************************************************************/
	///*!
	//	This matrix creates a rotation matrix from "angle" whose value
	//	is in radian. Save the resultant matrix in pResult.
	// */
	// /**************************************************************************/
	//void Mtx33RotRad(Matrix3x3& pResult, float angle)
	//{
	//	float cosA = std::cos(angle);
	//	float sinA = std::sin(angle);

	//	pResult.m00 = cosA; pResult.m01 = -sinA; pResult.m02 = 0.0f;
	//	pResult.m10 = sinA; pResult.m11 = cosA;  pResult.m12 = 0.0f;
	//	pResult.m20 = 0.0f; pResult.m21 = 0.0f;  pResult.m22 = 1.0f;
	//}

	///**************************************************************************/
	///*!
	//	This matrix creates a rotation matrix from "angle" whose value
	//	is in degree. Save the resultant matrix in pResult.
	// */
	// /**************************************************************************/
	//void Mtx33RotDeg(Matrix3x3& pResult, float angle)
	//{
	//	// convert angle from degree to radian
	//	float rad = angle * PIOVER180;
	//	Mtx33RotRad(pResult, rad);
	//}

	///**************************************************************************/
	///*!
	//	This functions calculated the transpose matrix of pMtx
	//	and saves it in pResult
	// */
	// /**************************************************************************/
	//void Mtx33Transpose(Matrix3x3& pResult, const Matrix3x3& pMtx)
	//{
	//	// swap the coordinates
	//	pResult.m00 = pMtx.m00;
	//	pResult.m01 = pMtx.m10;
	//	pResult.m02 = pMtx.m20;

	//	pResult.m10 = pMtx.m01;
	//	pResult.m11 = pMtx.m11;
	//	pResult.m12 = pMtx.m21;

	//	pResult.m20 = pMtx.m02;
	//	pResult.m21 = pMtx.m12;
	//	pResult.m22 = pMtx.m22;
	//}

	///**************************************************************************/
	///*!
	//	This function calculates the inverse matrix of pMtx and saves the
	//	result in pResult. If the matrix inversion fails, pResult
	//	would be set to NULL.
	//*/
	///**************************************************************************/
	//void Mtx33Inverse(Matrix3x3* pResult, float* determinant, const Matrix3x3& pMtx)
	//{
	//	// matrix reference
	//	/*
	//	00 01 02
	//	10 11 12
	//	20 21 22
	//	*/

	//	// determinanant = diagonal - anti diagonal
	//	*determinant = 0;

	//	float sum_diagonal =
	//		(pMtx.m00 * pMtx.m11 * pMtx.m22) +
	//		(pMtx.m10 * pMtx.m21 * pMtx.m02) +
	//		(pMtx.m01 * pMtx.m12 * pMtx.m20);

	//	float sum_antidiagonal =
	//		(pMtx.m02 * pMtx.m11 * pMtx.m20) +
	//		(pMtx.m12 * pMtx.m21 * pMtx.m00) +
	//		(pMtx.m22 * pMtx.m01 * pMtx.m10);

	//	*determinant = sum_diagonal - sum_antidiagonal;

	//	// if matrix inversion fails
	//	if (*determinant == 0)
	//	{
	//		pResult = NULL;
	//		return;
	//	}

	//	// if can inverse
	//	// cofactor

	//	Matrix3x3 mtx(0, 0, 0, 0, 0, 0, 0, 0, 0);

	//	for (int i = 0; i < 3; ++i) {
	//		for (int j = 0; j < 3; ++j)
	//		{
	//			mtx.m[i * 3 + j] =
	//				((pMtx.m[((j + 1) % 3) * 3 + (i + 1) % 3] *      // i + 1 row, j + 1 col
	//					pMtx.m[((j + 2) % 3) * 3 + (i + 2) % 3]) -     // i + 2 row, j + 2 col
	//					(pMtx.m[((j + 1) % 3) * 3 + (i + 2) % 3] *      // i + 2 row, j + 1 col
	//						pMtx.m[((j + 2) % 3) * 3 + (i + 1) % 3]))      // i + 1 row, j + 2 col
	//				* 1 / *determinant;
	//		}
	//	}
	//	*pResult = mtx;
	//}





} // end namespace png




