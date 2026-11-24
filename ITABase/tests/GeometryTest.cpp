#include <ITABase/Math/Geometry.h>
#include <IHTA/3DMath/line_segment.h>
#include <cmath>
#include <iostream>
#include <stdexcept>

using namespace ITABase::Math;
using namespace IHTA::N3DMath;

namespace
{
void check(bool condition)
{
	if(!condition) throw std::runtime_error("Geometry check failed");
}
bool near(float a, float b) { return std::abs(a-b) < 1.e-5f; }
void checkVector(const IhtaVector& a, const IhtaVector& b)
{
	check((a-b).GetLength() < 1.e-5f);
}
}

int main()
{
	// Exercise all projection branches, including translated and tilted planes.
	const IhtaVector origins[] = {{0,0,0}, {2,3,4}, {-1,2,-3}, {3,-2,5}};
	const IhtaVector edgesB[] = {{1,0,0}, {0,1,0}, {0,0,1}, {1,1,0}};
	const IhtaVector edgesC[] = {{0,1,0}, {0,0,1}, {1,0,0}, {0,1,1}};
	for(int i=0; i<4; ++i)
	{
		const auto a = origins[i], b = a+edgesB[i], c = a+edgesC[i];
		IhtaTriangle triangle(a,b,c);
		const auto normal = triangle.Normal();
		check(near(normal.GetLength(), 1));
		check(near(normal.Dot(b-a),0) && near(normal.Dot(c-a),0));
		checkVector(IhtaTriangle(a,c,b).Normal(), -normal);
		const auto inside = a + 0.25f*(b-a) + 0.25f*(c-a);
		float ab = -1, ac = -1;
		check(triangle.IntersectionPoint(inside,ab,ac));
		check(near(ab,0.25f) && near(ac,0.25f));
		check(triangle.IntersectionPoint(a,ab,ac));
		check(triangle.IntersectionPoint(0.5f*(a+b),ab,ac));
		check(!triangle.IntersectionPoint(inside+normal,ab,ac,1.e-5f));
		check(!triangle.IntersectionPoint(a+2.f*(b-a),ab,ac,1.e-5f));
		check(near(ab,2) && near(ac,0));
		IhtaVector contact(9,9,9);
		check(IhtaLineSegment(inside+normal,inside-normal).IntersectionTriangle(a,b,c,contact));
		checkVector(contact,inside);
		check(IhtaLineSegment(inside-normal,inside+normal).IntersectionTriangle(a,b,c,contact));
		check(IhtaLineSegment(inside+normal,inside).IntersectionTriangle(a,b,c,contact));
		check(IhtaLineSegment(inside,inside+normal).IntersectionTriangle(a,b,c,contact));
		contact = IhtaVector(9,9,9);
		check(!IhtaLineSegment(inside+normal,inside+2.f*normal).IntersectionTriangle(a,b,c,contact));
		checkVector(contact,IhtaVector(9,9,9));
		check(!IhtaLineSegment(a,b).IntersectionTriangle(a,b,c,contact));
		check(!IhtaLineSegment(inside,inside).IntersectionTriangle(a,b,c,contact));
		triangle.SetA(c); triangle.SetB(a); triangle.SetC(b);
		checkVector(triangle.GetA(),c); checkVector(triangle.GetB(),a); checkVector(triangle.GetC(),b);
	}
	const IhtaVector a(0,0,0), b(1,0,0), c(0,1,0);
	float ab, ac;
	IhtaTriangle triangle(a,b,c);
	check(!triangle.IntersectionPoint(IhtaVector(-0.000005f,0.5f,0),ab,ac));
	check(triangle.IntersectionPoint(IhtaVector(-0.000005f,0.5f,0),ab,ac,0.00001f));
	IhtaVector contact;
	check(IhtaLineSegment(IhtaVector(0,0,1),a).IntersectionTriangle(a,b,c,contact,0));
	check(!IhtaLineSegment(IhtaVector(0,0,1),IhtaVector(1,0,1)).IntersectionTriangle(a,b,c,contact,0));
	check(!IhtaTriangle(a,a,a).IntersectionPoint(a,ab,ac));
	check(ab == 0 && ac == 0);
	checkVector(IhtaTriangle(a,a,a).Normal(),a);
	check(!IhtaLineSegment(IhtaVector(0,0,1),IhtaVector(0,0,-1)).IntersectionTriangle(a,a,a,contact));
	check(near(IhtaLineSegment(a,IhtaVector(3,4,0)).GetLength(),5));
	std::cout << "Geometry checks passed\n";
}
