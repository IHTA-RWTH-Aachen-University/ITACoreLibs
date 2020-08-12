/*
 * ----------------------------------------------------------------
 *
 *		ITA Base
 *		(c) Copyright Institute of Technical Acoustics (ITA)
 *		RWTH Aachen University, Germany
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
 *
 *
 */


#include <ITABase/Math/Spline.h>
#include <ITAStopWatch.h>
#include <iostream>
#include <fstream>

//using namespace std;
bool MyCompare(std::vector<float> a, std::vector<float> b, float epsilon) { 
	if (a.size() != b.size()) return false;
	bool temp = true;
	for (int i = 0; i < a.size(); i++) {
		if (std::abs(a[i] - b[i]) > epsilon) {
			std::cout << "Value of index " << i << " differs over the tolerance of +-"<<epsilon << std::endl;
			temp = false;
		}
	}
	return temp;
}

int main(int iNumInArgs, char* pcInArgs[])
{
	/*
	//beispiel von TM interaktiv, look if it's working in general
	std::vector<float> vdSupportingPoints{1,7,12,15,19};
	std::vector<float> vdDataPoints = {8,10,7,8,7};
	int iPolynomialOrder = 3;
	IW_ITA_BASE_SPLINE::ITABase::CPiecewisePolynomial myPoly1 = IW_ITA_BASE_SPLINE::ITABase::Spline(vdSupportingPoints,vdDataPoints,iPolynomialOrder);
	if MyCompare(std::cout << "Quick and dirty test: "<< myPoly1.Value(5)<<" -hier soll grob 10 rauskommen;)";

	float epsilon = 0.1;
	//Matlab spline. DataPoints sind aus randi

	std::vector<float> vdDataPoints = { 13,14,2,14,10,2,5,9,15,15,3,15,11,4,0,-1,-5,-15,-11,-3,2 };
	std::vector<float> vdX = { -10,  float(1.5),  float(-7.898),3, float(3.3), float(9.9),-2 };
	std::vector<float> vdResult = { float(13.0000),  float(17.4325),    float(2.4282),    float(8.0000),    float(9.4143),   float(11.4819),    float(15.0000) };
	int iPolynomialOrder = 3;
	/*IW_ITA_BASE_SPLINE::ITABase::CPiecewisePolynomial myPoly1 = IW_ITA_BASE_SPLINE::ITABase::Spline(vdSupportingPoints, vdDataPoints, iPolynomialOrder);
	std::cout << "MATLAB SPLINE TEST 1" << std::endl;
	if (MyCompare(vdResult, myPoly1.Value(vdX),epsilon))
		std::cout << "Test 1 bestanden" << std::endl;

	std::vector<float> vdResult2 = { float(77.0000),    float(7.9485),   float(18.7512),   float(50.0000),   float(70.7647),   float(36.3051),   float(28.0000)
	*/
	//Test 2, Speedtest
	
	std::vector<float> vdSupportingPoints{ -10, -9, -8, -7, -6, -5, -4, -3, -2, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
	std::vector<float> vdDataPoints2{ 77,    80,    19,    49,    45,    65,    71,    76,    28,    68,    66,    17,12,    50,    96,    35,    59,    23,    76,    26,    51 };
	std::vector<float> vdX = { -10,  float(1.5),  float(-7.898),float(3.3), float(3.3), float(9.9),float(-2.5),float(8.9),float(0.01),float(-4.3) };
	IW_ITA_BASE_SPLINE::ITABase::CPiecewisePolynomial myPoly= ITABase::CubicSpline(vdSupportingPoints, vdDataPoints2);
	std::vector<float> result(10);
	ITAStopWatch myWatch = ITAStopWatch();
	std::cout << "Rueckgabe von piecwisePolynomial Objekten" << std::endl;

	for (int k = 0; k < 100; k++) {
		myWatch.start();
		myPoly = ITABase::CubicSpline(vdSupportingPoints, vdDataPoints2);
		myWatch.stop();
	}
	std::cout << myWatch << std::endl;
	myWatch.reset();
	std::cout << "Rueckgabe von vector Objekten" << std::endl;

	for (int k = 0; k < 100; k++) {
		myWatch.start();
		result = ITABase::CubicSpline(vdSupportingPoints, vdDataPoints2, vdX);
		myWatch.stop();
	}
	std::cout << myWatch << std::endl;
	
	/*
	//Test 3, export Coefficients to .txt to plot them in Matlab
	std::vector<float> vdSupportingPoints{ -10, -9, -8, -7, -6, -5, -4, -3, -2, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
	std::vector<float> vdDataPoints{ 77,    80,    19,    49,    45,    65,    71,    76,    28,    68,    66,    17,12,    50,    96,    35,    59,    23,    76,    26,    51 };
	std::vector<float> vdX = { -10,  float(1.5),  float(-7.898),float(3.3), float(3.3), float(9.9),float(-2.5),float(8.9),float(0.01),float(-4.3) };
	IW_ITA_BASE_SPLINE::ITABase::CPiecewisePolynomial myPoly = ITABase::CubicSpline(vdSupportingPoints, vdDataPoints);

	std::vector<float>::const_iterator itCoeff = myPoly.getCoefficients();//Access to private property...
	std::ofstream myFile;
	myFile.open("points.txt");
	for (int k = 0; k < vdDataPoints.size(); k++) {
		myFile << vdSupportingPoints[k] << ", " << vdDataPoints[k] << std::endl;
	}
	myFile.close();

	myFile.open("coeff.txt");
	for (int k = 0; k < vdDataPoints.size() - 1; k++) {
		myFile << itCoeff[4 * k] << ", " << itCoeff[4 * k + 1] << ", " << itCoeff[4 * k + 2] << ", " << itCoeff[4 * k + 3] << std::endl;
	}
	myFile.close();
	//Test 4 last check up

	//should equal the SupportingPoint
	std::cout << "At supportion Point 0, the calculated value should be 66: " << myPoly.Value(0) << std::endl;
	//should get specific Value
	std::cout << "At random Point x=0.5 the spline should interpolate ~40.9: " << myPoly.Value(0.5) << std::endl;
	//deviation test
	std::vector<float> vdBreakPoints = { 0, 1 };
	std::vector<float> vdCoeff = { 1,1,1};
	int iOrder = 2;
	IW_ITA_BASE_SPLINE::ITABase::CPiecewisePolynomial myPoly2 = ITABase::CPiecewisePolynomial(vdBreakPoints,vdCoeff,iOrder);
	myPoly2 = myPoly2.Derivation();
	std::cout << "The deviation of x^2+x+1 should be: " << myPoly2.getCoefficients()[0] << " * x + " << myPoly2.getCoefficients()[1] << std::endl;
	std::cout << "so the new polynoial only got " << myPoly2.NumCoefficients() << " coefficients." << std::endl;
	//should trhow exception
	myPoly2.Value(2);
	
	*/
	
	
	return 0;
}
