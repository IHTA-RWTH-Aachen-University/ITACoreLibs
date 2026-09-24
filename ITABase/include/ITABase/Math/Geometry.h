// Copyright 2026 Institute for Hearing Technology and Acoustics (IHTA), RWTH Aachen University
// SPDX-License-Identifier: Apache-2.0

#ifndef INCLUDE_WATCHER_ITA_BASE_GEOMETRY
#define INCLUDE_WATCHER_ITA_BASE_GEOMETRY

#include <IHTA/3DMath/vector.h>

namespace ITABase::Math
{
using IHTA::N3DMath::IhtaVector;
//same vertex order and barycentric convention as ViSTA.
class IhtaTriangle
{
public:
	IhtaTriangle(const IhtaVector& a, const IhtaVector& b, const IhtaVector& c) : m_A(a), m_B(b), m_C(c) {}
	IhtaVector GetA() const { return m_A; }
	IhtaVector GetB() const { return m_B; }
	IhtaVector GetC() const { return m_C; }
	void SetA(const IhtaVector& a) { m_A = a; }
	void SetB(const IhtaVector& b) { m_B = b; }
	void SetC(const IhtaVector& c) { m_C = c; }
	IhtaVector Normal() const { return (m_B - m_A).Cross(m_C - m_A).GetNormalized(); }

	/** p = a + ab*(b-a) + ac*(c-a)
	 * Returns true if the point is inside the triangle, false otherwise.
	 * ab and ac are the barycentric coordinates of the point.
	 * Epsilon is the tolerance for the barycentric coordinates.
	 */
	bool IntersectionPoint(const IhtaVector& point, float& ab, float& ac, float epsilon = 0.0f) const
	{
		ab = ac = 0.0f;
		const IhtaVector x = m_C - m_A, y = m_B - m_A, z = point - m_A;
		// Keep ViSTA's projection order, but check the omitted coordinate's
		// residual in every orientation (and allow exact hits at epsilon=0).
		int i = 1, j = 2, k = 0;
		float determinant = x[i]*y[j] - x[j]*y[i];
		if(std::abs(determinant) <= epsilon)
		{
			i = 2; j = 0; k = 1;
			determinant = x[i]*y[j] - x[j]*y[i];
			if(std::abs(determinant) <= epsilon)
			{
				i = 0; j = 1; k = 2;
				determinant = x[i]*y[j] - x[j]*y[i];
			}
		}
		if(std::abs(determinant) <= epsilon) return false;
		ac = (y[j]*z[i] - y[i]*z[j]) / determinant;
		ab = (x[i]*z[j] - x[j]*z[i]) / determinant;
		return std::abs(ac*x[k] + ab*y[k] - z[k]) <= epsilon
		    && ac >= -epsilon && ab >= -epsilon && ac + ab <= 1.0f + epsilon;
	}
private:
	IhtaVector m_A, m_B, m_C;
};

class IhtaLineSegment
{
public:
	IhtaLineSegment(const IhtaVector& start, const IhtaVector& end) : m_Start(start), m_End(end) {}
	float GetLength() const { return (m_End - m_Start).GetLength(); }

	/** Contact is only modified on success. Parallel, coplanar and zero-length
	 * segments return false. Epsilon follows ViSTA's determinant, barycentric
	 * and distance tests; it must be nonnegative.
	 */
	bool IntersectionTriangle(const IhtaVector& a, const IhtaVector& b, const IhtaVector& c,
	                          IhtaVector& contact, float epsilon = 0.00001f) const
	{
		const float length = GetLength();
		if(length == 0.0f) return false;
		const IhtaVector direction = (m_End - m_Start) / length;
		const IhtaVector e1 = b - a, e2 = c - a;
		const IhtaVector p = direction.Cross(e2);
		const float determinant = e1.Dot(p);
		if(determinant == 0.0f || std::abs(determinant) < epsilon) return false;
		const IhtaVector s = m_Start - a;
		const float inverse = 1.0f / determinant;
		const float u = inverse * s.Dot(p);
		if(u < -epsilon || u > 1.0f + epsilon) return false;
		const IhtaVector q = s.Cross(e1);
		const float v = inverse * direction.Dot(q);
		if(v < -epsilon || u + v > 1.0f + epsilon) return false;
		const float distance = inverse * e2.Dot(q);
		if(distance < -epsilon || distance > length + epsilon) return false;
		contact = distance * direction + m_Start;
		return true;
	}
private:
	IhtaVector m_Start, m_End;
};
}
#endif
