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

#include <vector>

#include <VistaBase/VistaVector3D.h>
#include <VistaMath/VistaGeometries.h>

#include <ITABaseDefinitions.h>

namespace ITABase
{
	namespace Math
	{
		class ITA_BASE_API CTriangulation
		{
		public:
			CTriangulation(const std::vector< VistaVector3D >& vvLoudspeakerPos, const VistaVector3D& vReproductionCenterPos);
			CTriangulation(const std::vector< VistaVector3D >& vvLoudspeakerPos, const std::vector< VistaVector3D >& vvTriangulationIndices, const VistaVector3D& vReproductionCenterPos = VistaVector3D(0, 0, 0));
			~CTriangulation();

			VistaTriangle* GetTriangleIntersectedBySourceDirection(const VistaVector3D& vSourceDir);
			bool IsDelaunayTriangulation(float epsilon = 1.0e-4);

		private:
			/* new Implementation @LVO */
			std::vector< VistaVector3D > m_vvLoudspeakerPos;

			/* Implementation from VBAP Renderer*/
			struct sLoudspeaker
			{
				std::string sIdentifier;
				int iIdentifier;
				int iChannel;
				VistaVector3D pos;
			};
			struct sSection
			{
				int iIdentifier;
				std::vector <int> iLSIdentifier;
				VistaPolygon Polygon;
			};

			VistaVector3D m_vCenterPosition;
			std::vector< sLoudspeaker > m_vLoudspeaker;
			std::vector< sSection > m_vSection;
			std::vector< VistaVector3D > m_vvTriangulationIndices;
			std::vector< VistaTriangle > m_vTriangulation;	//!< Triangulation all loudspeaker for the VBAP setup; Entries are the pos of the speaker safed in a VistaTriangle struct
			std::vector< std::vector< sLoudspeaker > > m_vvTriangulationLoudspeaker;	//!< Triangulation all loudspeaker for the VBAP setup; Entries are the actual loudspeaker according to m_voLoudspeaker

			void Triangulate();
		};
	}
}
