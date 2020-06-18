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
	//TODO: Calculate coefficients for polynomials
	return CPiecewisePolynomial(vdSupportingPoints, { 0.0, 0.0 }, iPolynomialOrder);
}
