#include <ITABase/Spline.h>
#include <ITAException.h>

#include <string>
#include <algorithm>
#include <cmath>

using namespace ITABase;

CPiecewisePolynomial::CPiecewisePolynomial(const std::vector<float>& vdBreakPoints, const std::vector<float>& vdCoeffs, const int iOrder)
	: iOrder(iOrder)
	, vdBreakPoints(vdBreakPoints)
	, vdCoefficients(vdCoeffs)
{
	if (iOrder < 0)
		ITA_EXCEPT_INVALID_PARAMETER("Polynom order must be greater or equal zero.");

	const int iMinimumNBreakPoints = std::max(2, iOrder + 1); // At least one interval
	if ( vdBreakPoints.size() < iMinimumNBreakPoints )
		ITA_EXCEPT_INVALID_PARAMETER("Number of break points not sufficient for polynom order: Expected " + std::to_string(iMinimumNBreakPoints) + " but got " + std::to_string(vdBreakPoints.size()) + ".");

	const int nCoeffs = NumIntervals() * (iOrder + 1);
	if (vdCoeffs.size() != nCoeffs)
		ITA_EXCEPT_INVALID_PARAMETER("Invalid number of coefficients: Expected " + std::to_string(nCoeffs) + " but got " + std::to_string(vdCoeffs.size()) + ".");

}

float CPiecewisePolynomial::Value(const float xValue) const
{
	// Check if x-value is inside boundaries
	// Find index of interval
	int iInterval = IntervalIndex(xValue);
	//TODO: get corresponding coefficients and calculate values
	std::vector<float>::const_iterator itCoef = CoefficientsOfInterval(iInterval);
	//f(x) = a1(x−x1)^3 + b1(x−x1)^2 + c1(x−x1) + d1
	float x0 = vdBreakPoints[iInterval];
	if (iOrder == 3)
		return itCoef[0] * pow(xValue - x0, 3) + itCoef[1] * pow(xValue - x0, 2) + itCoef[2] * (xValue - x0) + itCoef[3];
	else
		ITA_EXCEPT_INVALID_PARAMETER("currently only splines of order 3");
}

std::vector<float> ITABase::CPiecewisePolynomial::Value(const std::vector<float>& vdValues) const
{
	std::vector<float> result(vdValues.size());
	for (int i = 0; i < vdValues.size(); i++)
		result[i] = Value(vdValues[i]);
	return result;
}

int ITABase::CPiecewisePolynomial::IntervalIndex(const float xValue) const
{
	if (xValue < vdBreakPoints[0] || xValue > vdBreakPoints[NumIntervals()])
		ITA_EXCEPT_INVALID_PARAMETER("xValue is out of bounds");
	for (int i = 1; i < vdBreakPoints.size(); i++) {
		if (vdBreakPoints[i] > xValue)
			return i - 1;
	}
}

CPiecewisePolynomial CPiecewisePolynomial::Derivation() const
{
	//TODO: Check if this works correctly
	const int iNewOrder = std::max(0, iOrder - 1);						// Minimum order is zero
	const int iNewNumCoefficients = std::max(1, NumCoefficients() - 1);	// At least one coefficient

	std::vector<float> vdNewCoeffs( NumIntervals() * iNewNumCoefficients, 0.0);
	for (int idxPiece = 0; idxPiece < NumIntervals(); idxPiece++)
	{
		for (int idxCoeff = 0; idxCoeff < iOrder; idxCoeff++)
		{
			const int iCurrentOrder = iOrder - idxCoeff;
			const int idxOld = idxPiece * NumCoefficients() + idxCoeff;
			const int idxNew = idxPiece * iNewNumCoefficients + idxCoeff;
			vdNewCoeffs[idxNew] = vdCoefficients[idxOld] * iCurrentOrder;
		}
	}

	return CPiecewisePolynomial(vdBreakPoints, vdNewCoeffs, iNewOrder);
}

std::vector<float>::const_iterator ITABase::CPiecewisePolynomial::CoefficientsOfInterval(const int idxInterval) const
{
	if (idxInterval < 0 || idxInterval >= NumIntervals())
		ITA_EXCEPT_INVALID_PARAMETER("Index for interval is out of bounds.");

	return vdCoefficients.begin() + idxInterval * NumCoefficients();
}



CPiecewisePolynomial ITABase::Spline(const std::vector<float>& vdSupportingPoints, const std::vector<float>& vdDataPoints, const int iPolynomialOrder)
{
	/*setUp the bandmatrix M with the the h values. The vector with the coefficent b is called b.
	The vector with the linear approximations on the right hand side is called r.
	M * b = r
	Solve the bandmatrix M with the thomas algorithm and reconstruct the other coefficients according to:
	https://www.google.com/url?sa=t&rct=j&q=&esrc=s&source=web&cd=&cad=rja&uact=8&ved=2ahUKEwjcofWO_IrqAhUux4sKHT52AigQFjABegQIBRAB&url=http%3A%2F
	out of the b vector.
	*/
	if (vdSupportingPoints.size()!= vdDataPoints.size())
		ITA_EXCEPT_INVALID_PARAMETER("vdSupportingPoints and vdDataPoints need to have the same size");
	//TODO andere als Ordnung 3

	//Calculate h_i, formular 1.27b
	int iPoints = vdSupportingPoints.size();
	std::vector<float> vdH(iPoints-1);
	
	for (int i = 0; i < iPoints-1; i++) {
		vdH[i] = vdSupportingPoints[i + 1] - vdSupportingPoints[i];
		if (vdH[i] < 0) {
			ITA_EXCEPT_INVALID_PARAMETER("vdSupportingPoints needs to be sorted in ascending order");
		}
	}

	//SetUp the band matrix with lower, middle and upper diagonals. momentary only natural splines
	std::vector<float> vdLower(iPoints - 3), vdMiddle(iPoints - 2), vdUpper(iPoints - 3);
	for (int i = 0; i < iPoints - 3;i++) {
		vdLower[i] = vdH[i + 1];
	}
	vdUpper = vdLower;//TODO: non natural splines behave different -> put it in the loop
	
	for (int i = 0; i < iPoints - 2;i++) {
		vdMiddle[i] = 2 * (vdH[i] + vdH[i + 1]);
	}

	//excitation vector
	//TODO only for natural splines with S0=S_iPoints = 0
	std::vector<float> vdR(iPoints - 2);
	for (int i = 0; i < iPoints - 2; i++) 
		vdR[i] = 3 *( (vdDataPoints[i + 2] - vdDataPoints[i + 1]) / vdH[i + 1] - (vdDataPoints[i + 1] - vdDataPoints[i]) / vdH[i]);

	//solve bandmatrix and get the other coefficients
	std::vector<float> vdB = BandmatrixSolver(vdLower,vdMiddle,vdUpper,vdR);
	vdB.insert(vdB.begin(), 0.0);

	std::vector<float> vdA(iPoints - 1);
	std::vector<float> vdC(iPoints - 1);
	std::vector<float> vdD(iPoints - 1);
	
	vdB.push_back(0.0);//for ease of loop
	for (int i = 0; i < iPoints - 1; i++) {
		vdC[i] = (vdDataPoints[i + 1] - vdDataPoints[i]) / vdH[i] - (vdH[i]/3) * (2 * vdB[i] + vdB[i + 1]);
		vdA[i] = (vdB[i + 1] - vdB[i]) / (3 * vdH[i]);
	}
	vdB.pop_back();
	vdD = vdDataPoints;
	vdD.pop_back();

	//sort for Constructor CPiecewisePolynomial
	int iCoefficients = (iPoints - 1) * (iPolynomialOrder + 1);
	std::vector<float> vdCoefficients(iCoefficients);
	int k = 0;
	for (int k = 0; k < iPoints - 1;k++) {
		vdCoefficients[4*k] = vdA[k];
		vdCoefficients[4*k + 1] = vdB[k];
		vdCoefficients[4*k + 2] = vdC[k];
		vdCoefficients[4*k + 3] = vdD[k];
	}

	return CPiecewisePolynomial(vdSupportingPoints, vdCoefficients, iPolynomialOrder);
}

 std::vector<float> ITABase::BandmatrixSolver(const std::vector<float> vdLower,const std::vector<float> vdMiddle, const std::vector<float> vdUpper, const std::vector<float> vdExcitation)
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
