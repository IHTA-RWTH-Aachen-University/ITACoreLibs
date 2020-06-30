#include <ITABase/Spline.h>
#include <ITAException.h>

#include <string>
#include <algorithm>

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
	//TODO: Check if x-value is inside boundaries
	//TODO: Find index of interval, get corresponding coefficients and calculate values

	//Something like this might be necessary
	std::vector<float>::const_iterator itStart = CoefficientsOfInterval(0);
	std::vector<float>::const_iterator itEnd = itStart + NumCoefficients();
	for (std::vector<float>::const_iterator it = itStart; itStart < itEnd; it++)
	{
	}

	return 0.0;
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

	//TODO: Check if this is correct
	return vdCoefficients.begin() + idxInterval * NumCoefficients();
}



CPiecewisePolynomial ITABase::Spline(const std::vector<float>& vdSupportingPoints, const std::vector<float>& vdDataPoints, const int iPolynomialOrder)
{
	/*setUp the bandmatrix with the the h values, called M. The vektor with the Koefficents c is called c.
	The vector with the linear approximations on the right hand side is called r.
	M * c = r
	Solve the bandmatrix M with the thomsas algorithm and reconstruct the other coefficients according to:
	www.tm-mathe.de/Themen/html/funnatsplines.html
	out of the c vector.
	*/
	//Calculate h_i
	int iPoints = vdSupportingPoints.size();
	std::vector<float> vdH(iPoints-1);
	
	for (int i = 0; i < iPoints-1; i++) {//TODO needs tp be positiv
		vdH[i] = vdSupportingPoints[i + 1] - vdSupportingPoints[i];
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
	for (int i = 0; i < iPoints - 2; i++) {
		vdR[i] = (vdDataPoints[i + 2] - vdDataPoints[i + 1]) / vdH[i + 1] - (vdDataPoints[i + 1] - vdDataPoints[i]) / vdH[i];
		vdR[i] *= 3;
	}
/*
	// solving the band matrix with Thomas Algorithm
	//https://www.quantstart.com/articles/Tridiagonal-Matrix-Solver-via-Thomas-Algorithm/
	std::vector<float> vdC_star(iPoints - 3);
	std::vector<float> vdG_star(iPoints - 2);

	vdC_star[0] = vdUpper[0] / vdMiddle[0];
	vdG_star[0] = vdR[0] / vdMiddle[0];
	for (int i = 1; i < iPoints - 2; i++) {
		if(i<iPoints-3){
			vdC_star[i] = vdUpper[i] / (vdMiddle[i] - vdLower[i - 1] * vdC_star[i - 1]);
		}
		vdG_star[i] = (vdR[i] - vdG_star[i - 1] * vdLower[i - 1]) / (vdMiddle[i] - vdC_star[i - 1] * vdLower[i - 1]);
	}
	
	std::vector<float> vdB(iPoints - 1); // coeffzent b and solution of bandmatrix
	vdB[iPoints - 2] = vdG_star[iPoints - 3];
	for (int i = iPoints - 3; i > 0;) {
		vdB[i] = vdG_star[i] - vdC_star[i-1] * vdB[i + 1];
		i--;
	}
	*/
	
	//solving bandmatrix with "numerical recipees in C" page 51
	//if (vdMiddle[0] == 0)
	//ITA_EXCEPT_INVALID_PARAMETER("Matrix needs to be semi positiv definit.");
	std::vector<float> vdGamma(iPoints - 2);
	float fBeta = vdMiddle[0];
	std::vector<float> vdB(iPoints - 1); // coeffzent b and solution of bandmatrix
	
	vdB[1] = vdR[0]/vdMiddle[0];
	for (int j = 1; j < iPoints - 2; j++) {
		vdGamma[j] = vdUpper[j - 1] / fBeta;
		fBeta = vdMiddle[j] - vdLower[j - 1] * vdGamma[j];
		vdB[j + 1] = (vdR[j] - vdLower[j - 1] * vdB[j]) / fBeta;
	}
	for (int j = iPoints - 3; j > 0; j--) {//backsubstitution
		vdB[j] -= vdGamma[j] * vdB[j + 1];
	}


	//bandmatrix is solved, now get the other coefficients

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
	for (int i = 0; i < iCoefficients;) {
		vdCoefficients[i] = vdA[k];
		vdCoefficients[i + 1] = vdB[k];
		vdCoefficients[i + 2] = vdC[k];
		vdCoefficients[i + 3] = vdD[k];
		i += 4;
		k += 1;
	}

	return CPiecewisePolynomial(vdSupportingPoints, vdCoefficients, iPolynomialOrder);
}
