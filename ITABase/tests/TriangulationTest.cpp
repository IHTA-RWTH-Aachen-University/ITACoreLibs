#include <ITABase/Math/Triangulation.h>
#include <ITAConstants.h>
#include <IHTA/3DMath/vector.h>
#include <math.h>
#include <stdio.h>
#include <vector>
#include <iostream>
#include <iomanip>

using namespace std;
using namespace ITABase;
using namespace ITABase::Math;

bool TestDelaunayCondition( const CTriangulation* triangulation )
{
	if( !triangulation->IsDelaunayTriangulation( ) )
	{
		cout << "Error: Predefined Triangulation satisfies Delaunay condition, however \"IsDelaunayTriangulation\" indicates it doesn't." << endl;
		return false;
	}
	else
	{
		cout << "\"IsDelaunayTriangulation\" -- OK" << endl;
		return true;
	}
}

bool TestIntersectedTriangleDetection( const CTriangulation* triangulation )
{
	bool passed = true;
	// define test points
	const vector<IHTA::N3DMath::IhtaVector> vv3TestPos {
		IHTA::N3DMath::IhtaVector( 0, 0, -1 ),                                                                  // case node match
		IHTA::N3DMath::IhtaVector( -0.088826996301291, 0.392029462242860, -0.797359488602036 ),                 // case on triangle edge
		IHTA::N3DMath::IhtaVector( 0.193729508443099, 0.453823535457991, -0.631990887330380 ),                  // case inside triangle
		IHTA::N3DMath::IhtaVector( 2 * 0.193729508443099, 2 * 0.453823535457991, 2 * -0.631990887330380 ),      // outside hull inside triangle
		IHTA::N3DMath::IhtaVector( 0.5 * 0.193729508443099, 0.5 * 0.453823535457991, 0.5 * -0.631990887330380 ) // outside hull inside triangle
	};

	float ab, ac;
	IHTA::N3DMath::IhtaVector v3BarycentricCoords( 0, 0, 0 ), v3ReconstructedFromBary( 0, 0, 0 );

	for( size_t i = 0; i < vv3TestPos.size( ); i++ )
	{
		// function under test
		const ITABase::Math::IhtaTriangle* pTriangle = triangulation->GetTriangleIntersectedByPointDirection( vv3TestPos[i], v3BarycentricCoords );

		bool bInside = v3BarycentricCoords[0] > -1.0e-5 && v3BarycentricCoords[1] > -1.0e-5 && v3BarycentricCoords[2] > -1.0e-5;

		if( i == 0 && bInside )
		{
			cout << "Test case 1: Node match -- OK" << endl;
			cout << "Weights - " << v3BarycentricCoords << endl;
			passed = passed && true;
		}
		else if( i == 1 && bInside )
		{
			cout << "Test case 2: Triangle edge -- OK" << endl;
			cout << "Weights - " << v3BarycentricCoords << endl;
			passed = passed && true;
		}
		else if( i == 2 && bInside )
		{
			cout << "Test case 3: Inside triangle -- OK" << endl;
			cout << "Weights - " << v3BarycentricCoords << endl;
			passed = passed && true;
		}
		else if( i == 3 && bInside )
		{
			cout << "Test case 4: Inside triangle, at radius 2 -- OK" << endl;
			cout << "Weights - " << v3BarycentricCoords << endl;
			passed = passed && true;
		}
		else if( i == 4 && bInside )
		{
			cout << "Test case 5: Inside triangle, at radius 0.5 -- OK" << endl;
			cout << "Weights - " << v3BarycentricCoords << endl;
			passed = passed && true;
		}
		else
		{
			cout << "Error in test case " << i + 1 << ":  Found triangle is not intersected by point direction" << endl;
			cout << "Weights - " << v3BarycentricCoords << endl;
			passed = passed && false;
		}
	}
	if( passed )
		cout << "\"GetTriangleIntersectedByPointDirection\" -- OK" << endl;
	return passed;
}

int main( int, char** )
{
	int nTests = 0, nErrors = 0;
	// define points to be triangulated
	const vector<IHTA::N3DMath::IhtaVector> vv3LsPos { // 4-Design, 14 points
		                                   IHTA::N3DMath::IhtaVector( 0, 0, -1 ),
		                                   IHTA::N3DMath::IhtaVector( -0.17765, 0.78406, -0.59472 ),
		                                   IHTA::N3DMath::IhtaVector( 0.76784, -0.23818, -0.59472 ),
		                                   IHTA::N3DMath::IhtaVector( -0.59019, -0.54588, -0.59472 ),
		                                   IHTA::N3DMath::IhtaVector( -0.17765, -0.78406, 0.59472 ),
		                                   IHTA::N3DMath::IhtaVector( -0.59019, 0.54588, 0.59472 ),
		                                   IHTA::N3DMath::IhtaVector( 0.76784, 0.23818, 0.59472 ),
		                                   IHTA::N3DMath::IhtaVector( -0.87947, 0.36847, -0.30125 ),
		                                   IHTA::N3DMath::IhtaVector( 0.75884, 0.57741, -0.30125 ),
		                                   IHTA::N3DMath::IhtaVector( 0.12063, -0.94588, -0.30125 ),
		                                   IHTA::N3DMath::IhtaVector( -0.87947, -0.36847, 0.30125 ),
		                                   IHTA::N3DMath::IhtaVector( 0.12063, 0.94588, 0.30125 ),
		                                   IHTA::N3DMath::IhtaVector( 0.75884, -0.57741, 0.30125 ),
		                                   IHTA::N3DMath::IhtaVector( -1.2246e-16, 0, 1 )
	};
	// define center
	const IHTA::N3DMath::IhtaVector v3CenterPos = IHTA::N3DMath::IhtaVector( 0, 0, 0 );
	// define reference delaunay triangulation
	const vector<IHTA::N3DMath::IhtaVector> vv3TriangulationIndices {
		IHTA::N3DMath::IhtaVector( 0, 1, 8 ),   IHTA::N3DMath::IhtaVector( 0, 2, 9 ),   IHTA::N3DMath::IhtaVector( 0, 3, 7 ),   IHTA::N3DMath::IhtaVector( 0, 7, 1 ),  IHTA::N3DMath::IhtaVector( 0, 8, 2 ),
		IHTA::N3DMath::IhtaVector( 0, 9, 3 ),   IHTA::N3DMath::IhtaVector( 1, 5, 11 ),  IHTA::N3DMath::IhtaVector( 1, 7, 5 ),   IHTA::N3DMath::IhtaVector( 1, 11, 8 ), IHTA::N3DMath::IhtaVector( 2, 6, 12 ),
		IHTA::N3DMath::IhtaVector( 2, 8, 6 ),   IHTA::N3DMath::IhtaVector( 2, 12, 9 ),  IHTA::N3DMath::IhtaVector( 3, 4, 10 ),  IHTA::N3DMath::IhtaVector( 3, 9, 4 ),  IHTA::N3DMath::IhtaVector( 3, 10, 7 ),
		IHTA::N3DMath::IhtaVector( 4, 9, 12 ),  IHTA::N3DMath::IhtaVector( 4, 12, 13 ), IHTA::N3DMath::IhtaVector( 4, 13, 10 ), IHTA::N3DMath::IhtaVector( 5, 7, 10 ), IHTA::N3DMath::IhtaVector( 5, 10, 13 ),
		IHTA::N3DMath::IhtaVector( 5, 13, 11 ), IHTA::N3DMath::IhtaVector( 6, 8, 11 ),  IHTA::N3DMath::IhtaVector( 6, 11, 13 ), IHTA::N3DMath::IhtaVector( 6, 13, 12 )
	};
	const CTriangulation* triangulation = new CTriangulation( vv3LsPos, vv3TriangulationIndices, v3CenterPos );


	// ---------- Start Tests ----------
	cout << setprecision( 2 );
	cout << "\tStarting Tests for Triangulation\t" << endl;
	cout << "------------------------------------------------" << endl << endl;

	cout << "------------ Test 1 ------------" << endl;
	cout << "Check Delaunay condition function with predefined triangulation from matlab" << endl;
	nErrors += TestDelaunayCondition( triangulation ) ? 0 : 1;
	nTests += 1;
	cout << endl;

	cout << "------------ Test 2 ------------" << endl;
	cout << "Check calculation of intersected triangles for different cases" << endl;
	nErrors += TestIntersectedTriangleDetection( triangulation ) ? 0 : 1;
	nTests += 1;
	cout << endl;

	// --------- All Tests finished ----------
	cout << "------------------------------------------------" << endl;
	cout << "All tests finished -- Passed " << nTests - nErrors << " of " << nTests << " tests" << endl;

	return 0;
}
