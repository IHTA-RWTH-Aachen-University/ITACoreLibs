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


#include <ITABase/Spline.h>

#include <iostream>

//using namespace std;

int main(int iNumInArgs, char* pcInArgs[])
{
	std::vector<float> vdSupportingPoints{1,7,12,15,19};
	std::vector<float> vdDataPoints = {8,10,7,8,7};
	//std::vector<float> vdSolution{ -0.01045, 0, 0.7091, 8, 0.0304, -1.88185, -0.4194, 10, -0.05005, 0.268014, -0.02026, 7, 0.01520, -0.182432, 0.2365, 8 };
	int iPolynomialOrder = 3;
	IW_ITA_BASE_SPLINE::ITABase::CPiecewisePolynomial myPoly = IW_ITA_BASE_SPLINE::ITABase::Spline(vdSupportingPoints,vdDataPoints,iPolynomialOrder);
	std::cout << "Quick and dirty test: "<< myPoly.Value(5)<<" -hier soll grob 10 rauskommen;)";

	/*for (int i=0; it < vdDataPoints.size(); i++) {
		std::cout << vdSolution[i] - myPoly.get_Coefficient(i);
	}
	*/
	return 0;
}
