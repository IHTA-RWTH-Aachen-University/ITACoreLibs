/*
 * ----------------------------------------------------------------
 *
 *		ITA core libs
 *		(c) Copyright Institute of Technical Acoustics (ITA)
 *		RWTH Aachen University, Germany, 2015-2025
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

#ifndef IW_ITA_BASE_TRIANGULATION
#define IW_ITA_BASE_TRIANGULATION

#include <ITABaseDefinitions.h>
#include <IHTA/3DMath/vector.h>
#include <ITABase/Math/Geometry.h>
#include <vector>

namespace ITABase
{
	namespace Math
	{
		class ITA_BASE_API CTriangulation
		{
			class VAVec;
			class CLoudspeaker;

		public:
			// Legacy Constructor
			CTriangulation( const std::vector<IHTA::N3DMath::IhtaVector>& vv3Loudspeaker, const std::vector<std::string>& vsID, const std::vector<int>& viID,
			                const std::vector<int>& viChannel, const IHTA::N3DMath::IhtaVector& vReproductionCenterPos = IHTA::N3DMath::IhtaVector( 0, 0, 0 ) );
			CTriangulation( const std::vector<IHTA::N3DMath::IhtaVector>& vvLoudspeakerPos, const IHTA::N3DMath::IhtaVector& vReproductionCenterPos );
			CTriangulation( const std::vector<IHTA::N3DMath::IhtaVector>& vvLoudspeakerPos, const std::vector<IHTA::N3DMath::IhtaVector>& vvTriangulationIndices,
			                const IHTA::N3DMath::IhtaVector& vReproductionCenterPos = IHTA::N3DMath::IhtaVector( 0, 0, 0 ) );
			~CTriangulation( );

			int NumPoints( ) const;
			bool GetPointIndicesFromTriangle( const ITABase::Math::IhtaTriangle& vtTriangle, IHTA::N3DMath::IhtaVector& v3PointIndices ) const;
			bool IsDelaunayTriangulation( const float epsilon = 1.0e-4 ) const;
			const ITABase::Math::IhtaTriangle* GetTriangleIntersectedByPointDirection( const IHTA::N3DMath::IhtaVector& vPoint, IHTA::N3DMath::IhtaVector& vBarycentricCoords, int& iTriangleIndex,
			                                                             const bool bIsReferenced = false, const float epsilon = 1.0e-4 ) const;
			const ITABase::Math::IhtaTriangle* GetTriangleIntersectedByPointDirection( const IHTA::N3DMath::IhtaVector& vPoint, IHTA::N3DMath::IhtaVector& vBarycentricCoords, const bool bIsReferenced = false,
			                                                             const float epsilon = 1.0e-4 ) const;
			const ITABase::Math::IhtaTriangle* GetTriangleIntersectedByPointDirection( const IHTA::N3DMath::IhtaVector& vPoint, const bool bIsReferenced = false,
			                                                             const float epsilon = 1.0e-4 ) const;

			// Operators
			inline ITABase::Math::IhtaTriangle operator[]( int i ) const { return m_vtTriangulation[i]; }

			inline IHTA::N3DMath::IhtaVector operator( )( int i ) const { return m_vv3TriangulationIndices[i]; }

		private:
			/* new Implementation @LVO */
			std::vector<IHTA::N3DMath::IhtaVector> m_vv3LoudspeakerPos;
			IHTA::N3DMath::IhtaVector m_v3CenterPosition;
			std::vector<IHTA::N3DMath::IhtaVector> m_vv3TriangulationIndices;
			std::vector<ITABase::Math::IhtaTriangle> m_vtTriangulation;

			/* Implementation from VBAPFreeFieldRenderer */
			class VAVec3
			{
			public:
				double x, y, z;
			};
			// Loudspeaker
			class CLoudspeaker
			{
			public:
				std::string sIdentifier;
				int iIdentifier;
				int iChannel;
				VAVec3 pos;
			};

			std::vector<CLoudspeaker> m_voLoudspeaker; //!< List of all loudspeaker for the VBAP setup
			// Each IhtaVector stores the three speaker indices of a triangle
			std::vector<std::vector<CLoudspeaker> >
			    m_voTriangulationLoudspeaker; //!< Triangulation all loudspeaker for the VBAP setup; Entries are the actual loudspeaker according to m_voLoudspeaker

			void Triangulate( );
		};

		// ---------- Helper functions ----------
		float calculateCircumcenter3D( const ITABase::Math::IhtaTriangle& tTriangle, IHTA::N3DMath::IhtaVector& vCenter );
		float sphereEquation( const IHTA::N3DMath::IhtaVector& vCenter, const IHTA::N3DMath::IhtaVector& vPoint );
	} // namespace Math
} // namespace ITABase

#endif // IW_ITA_BASE_TRIANGULATION