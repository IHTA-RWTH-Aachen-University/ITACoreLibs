#include <ITABase/Math/PiecewisePolynomial.h>
#include <ITAException.h>

#include <string>
#include <algorithm>
#include <cmath>
#include <ITABase/Math/LinearAlgebra.h>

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

 