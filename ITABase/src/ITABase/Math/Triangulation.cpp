/*
 * ----------------------------------------------------------------
 *
 *		ITA core libs
 *		(c) Copyright Institute of Technical Acoustics (ITA)
 *		RWTH Aachen University, Germany, 2015-2021
 *
 * ----------------------------------------------------------------
 *				    ____  __________  _______
 *				   //  / //__   ___/ //  _   |
 *				  //  /    //  /    //  /_|  |
 *				 //  /    //  /    //  ___   |
 *				//__/    //__/    //__/   |__|
 *
 * ----------------------------------------------------------------
 *
 */

#include <algorithm>

#include <ITAFastMath.h>
#include <ITABase/Math/Triangulation.h>

using namespace ITABase;
using namespace ITABase::Math;


/* Constructors */
CTriangulation::CTriangulation(const std::vector< VistaVector3D >& vvLoudspeakerPos, const VistaVector3D& vReproductionCenterPos)
{
	
}

CTriangulation::CTriangulation(const std::vector< VistaVector3D >& vvLoudspeakerPos, const std::vector< VistaVector3D >& vvTriangulationIndices, const VistaVector3D& vReproductionCenterPos)
	:m_vvTriangulationIndices(vvTriangulationIndices), m_vCenterPosition(vReproductionCenterPos)
{
	// Reference LS positions to vReproductionCenterPos, so that the new center is (0, 0, 0)
	VistaVector3D vReferencedLoudspeakerPos;
	for (int i = 0; i < vvLoudspeakerPos.size(); i++)
	{
		vReferencedLoudspeakerPos = vvLoudspeakerPos[i] - vReproductionCenterPos;
		//vReferencedLoudspeakerPos.Normalize();
		m_vvLoudspeakerPos.push_back(vReferencedLoudspeakerPos);
	}

	// Construct triangles from given Triangulation
	VistaVector3D currentTriangle;
	for (int i = 0; i < m_vvTriangulationIndices.size(); i++)
	{
		currentTriangle = m_vvTriangulationIndices[i];
		m_vTriangulation.push_back(VistaTriangle(m_vvLoudspeakerPos[currentTriangle[0]], m_vvLoudspeakerPos[currentTriangle[1]], m_vvLoudspeakerPos[currentTriangle[2]]));
	}
}

/* Destructor */
CTriangulation::~CTriangulation() {}


/* Methods */
VistaTriangle* CTriangulation::GetTriangleIntersectedBySourceDirection(const VistaVector3D& vSourceDir)
{
	// Get closest speaker
	VistaVector3D vRelSourceDir = vSourceDir - m_vCenterPosition;
	double dCurrentDistance;
	double dMinDistance;
	int iClosestSpeaker = -1;
	for (int i = 0; i < m_vvLoudspeakerPos.size(); i++)
	{
		dCurrentDistance = (m_vvLoudspeakerPos[i] - vRelSourceDir).GetLength();
		if (i == 0 || dCurrentDistance < dMinDistance) 
		{
			dMinDistance = dCurrentDistance;
			iClosestSpeaker = i;
		}
	}

	// Get triangles that contain closest speaker
	VistaTriangle* vtIntersectedTriangle;
	for (int i = 0; i < m_vTriangulation.size(); i++)
	{
		if (m_vvTriangulationIndices[i][0] == iClosestSpeaker || m_vvTriangulationIndices[i][1] == iClosestSpeaker || m_vvTriangulationIndices[i][2] == iClosestSpeaker)
		{
			float bary_ab, bary_ac;
			if (m_vTriangulation[i].IntersectionPoint(vRelSourceDir, bary_ab, bary_ac, 1e-3))
				return &m_vTriangulation[i];

		}
	}
	return nullptr;
}

float calculateCircumcenter3D(VistaTriangle& tTriangle, VistaVector3D& vCenter)
{
	// Taken from https://gamedev.stackexchange.com/questions/60630/how-do-i-find-the-circumcenter-of-a-triangle-in-3d
	/*
	* Let A, B, C, M be points in R³ and T = {A, B, C} be a Triangle. Then the circumcenter M of T is calculated as
	* 
	*           ||C-A||² * [(B-A) x (C-A)] x (B-A) + ||B-A||² * (C-A) x [(B-A) x (C-A)]
	*  M = A + -------------------------------------------------------------------------.
	*                                  2 * ||(B-A) x (C-A)||²
	* 
	* 
	*/
	VistaVector3D vA2B = tTriangle.GetB() - tTriangle.GetA();
	VistaVector3D vA2C = tTriangle.GetC() - tTriangle.GetA();
	VistaVector3D vABxAC = vA2B.Cross(vA2C);

	VistaVector3D vA2M = (vABxAC.Cross(vA2B) * vA2C.GetLengthSquared() + vA2C.Cross(vABxAC) * vA2B.GetLengthSquared()) / (2 * vABxAC.GetLengthSquared());

	vCenter = tTriangle.GetA() + vA2M;
	return vA2M.GetLength();
}

float sphereEquation(VistaVector3D& vCenter, VistaVector3D& vPoint)
{
	/*
	*  r² (<)= (x - m_x)² + (y - m_y)² + (z - m_z)²
	*        = ||P - M||²
	*/
	return (vPoint - vCenter).GetLength();
}

bool CTriangulation::IsDelaunayTriangulation(float epsilon)
{
	VistaVector3D vCenter;
	float fRadius;
	bool bBelongsToTriangle;
	for (int i = 0; i < m_vTriangulation.size(); ++i)
	{
		fRadius = calculateCircumcenter3D(m_vTriangulation[i], vCenter);

		for (int j = 0; j < m_vvLoudspeakerPos.size(); ++j)
		{
			bBelongsToTriangle = m_vvTriangulationIndices[i][1] == j || m_vvTriangulationIndices[i][2] == j || m_vvTriangulationIndices[i][3] == j;
			if (~bBelongsToTriangle && (sphereEquation(vCenter, m_vvLoudspeakerPos[j]) - fRadius) < -epsilon)
				return false;
		}
	}
	return true;
}
