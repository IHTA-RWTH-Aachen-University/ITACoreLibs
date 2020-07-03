#include <ITAException.h>
#include <ITABase/Math/LinearAlgebra.h>
#include <string>


using namespace ITABase;

 std::vector<float> Math::BandmatrixSolver(const std::vector<float> vdLower,const std::vector<float> vdMiddle, const std::vector<float> vdUpper, const std::vector<float> vdExcitation)
{
	//solving bandmatrix with "numerical recipees in C" page 51

	if (vdMiddle[0] == 0)
		ITA_EXCEPT_INVALID_PARAMETER("Matrix needs to be semi positiv definit.");
	if (vdMiddle.size() != vdExcitation.size() || vdLower.size() != vdUpper.size() || vdExcitation.size() != vdLower.size() + 1)
		ITA_EXCEPT_INVALID_PARAMETER("Dimensions of arguments missmatch.");

	int n = vdMiddle.size();

	std::vector<float> vdGamma(n);
	float fBeta = vdMiddle[0];
	std::vector<float> vdB(n); //solution of bandmatrix

	vdB[0] = vdExcitation[0] / vdMiddle[0];
	for (int j = 1; j < n; j++) {
		vdGamma[j] = vdUpper[j - 1] / fBeta;
		fBeta = vdMiddle[j] - vdLower[j - 1] * vdGamma[j];
		vdB[j] = (vdExcitation[j] - vdLower[j - 1] * vdB[j-1]) / fBeta;
	}
	for (int j = n-2; j >= 0; j--) {//backsubstitution
		vdB[j] -= vdGamma[j+1] * vdB[j + 1];
	}
	
return vdB;
}
