/*
 * ----------------------------------------------------------------
 *
 *		ITA core libs
 *		(c) Copyright Institute of Technical Acoustics (ITA)
 *		RWTH Aachen University, Germany, 2015-2023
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

#include "ITABase/Math/Triangulation.h"
#include "ITAException.h"

#include <libqhullcpp/Qhull.h>
#include <libqhullcpp/QhullFacetList.h>
#include <libqhullcpp/QhullFacet.h>
#include <libqhullcpp/QhullVertexSet.h>

namespace ITABase::Math
{
	/* Constructors */
	CTriangulation::CTriangulation( const std::vector<VistaVector3D>& vv3LoudspeakerPos, const VistaVector3D& v3ReproductionCenterPos )
		: m_v3CenterPosition( v3ReproductionCenterPos )
	{
		const int dimension = 3;
		const int nPoints   = vv3LoudspeakerPos.size( );
		double* points = new double [nPoints * dimension];
		VistaVector3D v3ReferencedPos;

		for( int i = 0; i < nPoints; i++ )
		{
			int p_idx = i * dimension;
			v3ReferencedPos = vv3LoudspeakerPos[i] - m_v3CenterPosition;
			v3ReferencedPos.Normalize( );
			for( int j = 0; j < dimension; j++ )
			{
				points[p_idx + j] = ( vv3LoudspeakerPos[i] )[j];
			}

			m_vv3LoudspeakerPos.push_back( v3ReferencedPos );
		}
		// Calculate Triangulation
		orgQhull::Qhull* qhull = new orgQhull::Qhull( "", dimension, nPoints, points, "Qt" );

		std::vector<orgQhull::QhullFacet> facets = qhull->facetList( ).toStdVector( );
		for( auto facet = facets.begin( ); facet != facets.end( ); ++facet )
		{
			std::vector<orgQhull::QhullVertex> vertices = facet->vertices( ).toStdVector( );
			// Reverse ordering of points to get outward pointing triangle normals
			auto indices = VistaVector3D( vertices[2].point( ).id( ), vertices[1].point( ).id( ), vertices[0].point( ).id( ) );

			m_vv3TriangulationIndices.push_back( indices );
			m_vtTriangulation.push_back( VistaTriangle( m_vv3LoudspeakerPos[indices[0]], m_vv3LoudspeakerPos[indices[1]], m_vv3LoudspeakerPos[indices[2]] ) );
		}
	}

	/* Destructor */
	CTriangulation::~CTriangulation( ) {}


	// ---------- Methods ----------
	int CTriangulation::NumPoints( ) const { return (int)m_vv3LoudspeakerPos.size( ); }

	bool CTriangulation::GetPointIndicesFromTriangle( const VistaTriangle& vtTriangle, VistaVector3D& v3PointIndices ) const
	{
		for( size_t i = 0; i < m_vtTriangulation.size( ); i++ )
		{
			if( vtTriangle.GetA( ) == m_vtTriangulation[i].GetA( ) && vtTriangle.GetB( ) == m_vtTriangulation[i].GetB( ) &&
			    vtTriangle.GetC( ) == m_vtTriangulation[i].GetC( ) )
				v3PointIndices = m_vv3TriangulationIndices[i];
			return true;
		}
		return false;
	}

	bool CTriangulation::IsDelaunayTriangulation( const float epsilon ) const
	{
		VistaVector3D vCenter;
		float fRadius;
		bool bBelongsToTriangle;
		for( int i = 0; i < m_vtTriangulation.size( ); ++i )
		{
			fRadius = calculateCircumcenter3D( m_vtTriangulation[i], vCenter );

			for( int j = 0; j < m_vv3LoudspeakerPos.size( ); ++j )
			{
				bBelongsToTriangle = m_vv3TriangulationIndices[i][1] == j || m_vv3TriangulationIndices[i][2] == j || m_vv3TriangulationIndices[i][3] == j;
				if( !bBelongsToTriangle && ( sphereEquation( vCenter, m_vv3LoudspeakerPos[j] ) - fRadius ) < -epsilon )
					return false;
			}
		}
		return true;
	}

	const VistaTriangle* CTriangulation::GetTriangleIntersectedByPointDirection( const VistaVector3D& vPoint, VistaVector3D& vBarycentricCoords, int& iTriangleIndex,
	                                                                             const bool bIsReferenced, const float epsilon ) const
	{
		// Reference point to center position
		VistaVector3D vPointRelative = bIsReferenced ? vPoint : vPoint - m_v3CenterPosition;

		// Get closest speaker
		double dCurrentDistance;
		double dMinDistance;
		int iClosestSpeaker = -1;
		for( size_t i = 0; i < m_vv3LoudspeakerPos.size( ); i++ )
		{
			dCurrentDistance = ( m_vv3LoudspeakerPos[i] - vPointRelative ).GetLength( );
			if( i == 0 || dCurrentDistance < dMinDistance )
			{
				dMinDistance    = dCurrentDistance;
				iClosestSpeaker = i;
			}
		}

		// Get triangles that contain closest speaker
		VistaTriangle* vtIntersectedTriangle;
		VistaVector3D vTriangleNormal;
		for( size_t i = 0; i < m_vtTriangulation.size( ); i++ )
		{
			if( m_vv3TriangulationIndices[i][0] == iClosestSpeaker || m_vv3TriangulationIndices[i][1] == iClosestSpeaker ||
			    m_vv3TriangulationIndices[i][2] == iClosestSpeaker )
			{
				float bary_a = 1, bary_b, bary_c;
				// Scaling factor that projects vPoint (P) onto the plane spanned by the triangle (A, B, C)
				// Assume n to be the plane's normal vector and P' = r * P to be the projection of P onto that plane, then
				// (P' - A) * n = 0  <==>  (r*P - A) * n = 0  <==>  r*P*n - A*n = 0  <==>  r = A*n / P*n  (Also works with B or C)
				vTriangleNormal = m_vtTriangulation[i].Normal( );
				float r         = m_vtTriangulation[i].GetA( ).Dot( vTriangleNormal ) / vPointRelative.Dot( vTriangleNormal );
				if( r < 0 )
					continue;

				m_vtTriangulation[i].IntersectionPoint( r * vPointRelative, bary_b, bary_c, epsilon );
				bary_a -= bary_b + bary_c;
				if( bary_a > -epsilon && bary_b > -epsilon && bary_c > -epsilon )
				{
					bary_a = std::abs( bary_a ) < epsilon ? 0 : std::abs( bary_a );
					bary_b = std::abs( bary_b ) < epsilon ? 0 : std::abs( bary_b );
					bary_c = std::abs( bary_c ) < epsilon ? 0 : std::abs( bary_c );

					vBarycentricCoords.SetValues( bary_a, bary_b, bary_c );
					iTriangleIndex = (int)i;
					return &m_vtTriangulation[i];
				}
			}
		}
		vBarycentricCoords.SetToZeroVector( );
		iTriangleIndex = -1;
		return nullptr;
	}

	const VistaTriangle* CTriangulation::GetTriangleIntersectedByPointDirection( const VistaVector3D& vPoint, VistaVector3D& vBarycentricCoords, const bool bIsReferenced,
	                                                                             const float epsilon ) const
	{
		int iTriangleIndex;
		return GetTriangleIntersectedByPointDirection( vPoint, vBarycentricCoords, iTriangleIndex, bIsReferenced, epsilon );
	}

	const VistaTriangle* CTriangulation::GetTriangleIntersectedByPointDirection( const VistaVector3D& vPoint, const bool bIsReferenced, const float epsilon ) const
	{
		VistaVector3D vBarycentricCoords;
		return GetTriangleIntersectedByPointDirection( vPoint, vBarycentricCoords, bIsReferenced, epsilon );
	}

} // namespace ITABase::Math

// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// ---------- Helper functions ----------
float ITABase::Math::calculateCircumcenter3D( const VistaTriangle& tTriangle, VistaVector3D& vCenter )
{
	// Taken from https://gamedev.stackexchange.com/questions/60630/how-do-i-find-the-circumcenter-of-a-triangle-in-3d
	/*
	 * Let A, B, C, M be points in R^3 and T = {A, B, C} be a Triangle. Then the circumcenter M of T is calculated as
	 *
	 *           ||C-A||^2 * [(B-A) x (C-A)] x (B-A) + ||B-A||^2 * (C-A) x [(B-A) x (C-A)]
	 *  M = A + ---------------------------------------------------------------------------.
	 *                                   2 * ||(B-A) x (C-A)||^2
	 *
	 *
	 */
	VistaVector3D vA2B   = tTriangle.GetB( ) - tTriangle.GetA( );
	VistaVector3D vA2C   = tTriangle.GetC( ) - tTriangle.GetA( );
	VistaVector3D vABxAC = vA2B.Cross( vA2C );

	VistaVector3D vA2M = ( vABxAC.Cross( vA2B ) * vA2C.GetLengthSquared( ) + vA2C.Cross( vABxAC ) * vA2B.GetLengthSquared( ) ) / ( 2 * vABxAC.GetLengthSquared( ) );

	vCenter = tTriangle.GetA( ) + vA2M;
	return vA2M.GetLength( );
}

float ITABase::Math::sphereEquation( const VistaVector3D& vCenter, const VistaVector3D& vPoint )
{
	/*
	 *  r^2 (<)= (x - m_x)^2 + (y - m_y)^2 + (z - m_z)^2
	 *         = ||P - M||^2
	 */
	return ( vPoint - vCenter ).GetLength( );
}
