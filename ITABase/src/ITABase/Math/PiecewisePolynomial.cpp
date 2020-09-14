#include <ITABase/Math/PiecewisePolynomial.h>
#include <ITAException.h>

#include <string>
#include <algorithm>
#include <cmath>
#include <ITABase/Math/LinearAlgebra.h>

using namespace ITABase;
using namespace ITABase::Math;

CPiecewisePolynomial::CPiecewisePolynomial(const std::vector<double>& vdBreakPoints, const std::vector<double>& vdCoeffs, const int iOrder)
	: iOrder(iOrder)
	, vdBreakPoints(vdBreakPoints)
	, vdCoefficients(vdCoeffs)
{
	if (iOrder < 0)
		ITA_EXCEPT_INVALID_PARAMETER("Polynom order must be greater or equal zero.");

	const int iMinimumNBreakPoints = 2; // At least one interval
	if ( vdBreakPoints.size() < iMinimumNBreakPoints )
		ITA_EXCEPT_INVALID_PARAMETER("Number of break points not sufficient for polynom order: Expected " + std::to_string(iMinimumNBreakPoints) + " but got " + std::to_string(vdBreakPoints.size()) + ".");

	const int nCoeffs = NumIntervals() * (iOrder + 1);
	if (vdCoeffs.size() != nCoeffs)
		ITA_EXCEPT_INVALID_PARAMETER("Invalid number of coefficients: Expected " + std::to_string(nCoeffs) + " but got " + std::to_string(vdCoeffs.size()) + ".");

}
CPiecewisePolynomial::CPiecewisePolynomial(const std::vector<float>& vdBreakPnts, const std::vector<float>& vdCoeffs, const int iOrder)
	: iOrder(iOrder)
{
	/*
		auto doubles_BreakPoints = std::vector<double>(vdBreakPnts.begin(), vdBreakPnts.end());
	auto double_vdCoeffs = std::vector<double>(vdCoeffs.begin(), vdCoeffs.end());
	CPiecewisePolynomial(doubles_BreakPoints, double_vdCoeffs, iOrder);
	*/
	auto doubles_BreakPoints = std::vector<double>(vdBreakPnts.begin(), vdBreakPnts.end());
	auto double_vdCoeffs = std::vector<double>(vdCoeffs.begin(), vdCoeffs.end());
	vdCoefficients = double_vdCoeffs;
	vdBreakPoints = doubles_BreakPoints;
	if (iOrder < 0)
		ITA_EXCEPT_INVALID_PARAMETER("Polynom order must be greater or equal zero.");

	const int iMinimumNBreakPoints = 2; // At least one interval
	if (vdBreakPnts.size() < iMinimumNBreakPoints)
		ITA_EXCEPT_INVALID_PARAMETER("Number of break points not sufficient for polynom order: Expected " + std::to_string(iMinimumNBreakPoints) + " but got " + std::to_string(vdBreakPoints.size()) + ".");

	const int nCoeffs = NumIntervals() * (iOrder + 1);
	if (vdCoeffs.size() != nCoeffs)
		ITA_EXCEPT_INVALID_PARAMETER("Invalid number of coefficients: Expected " + std::to_string(nCoeffs) + " but got " + std::to_string(vdCoeffs.size()) + ".");

}
double CPiecewisePolynomial::Value(const double & xValue, bool bExtrapolate) const
{
	//a(x-x0)^(n) + b(x-x0)^(n-1) + c(x-x0)^(n-2) +...
	int iInterval = IntervalIndex(xValue, bExtrapolate);
	

	if (iInterval == -1) {//out of bounds
		CPiecewisePolynomial ppDerivative = this->Derivation();
		if (xValue < vdBreakPoints[0]) iInterval = 0;
		else iInterval = NumIntervals();
		
		double fX0 = vdBreakPoints[iInterval];
		return ppDerivative.Value(fX0) * ( xValue - fX0) + this->Value(fX0); //y=m(x-x0)+d
	}
	//inside bounds
	std::vector<double>::const_iterator itCoef = CoefficientsOfInterval(iInterval);
	const double x0 = vdBreakPoints[iInterval];
	double fResult = 0;
	for (int idx = 0; idx <= iOrder;  idx++) { //adding up the parts of the polynomial
		fResult += itCoef[idx] * pow(xValue - x0, iOrder - idx);
	}
	return fResult;
}
double CPiecewisePolynomial::Value(const float& xValue, bool bExtrapolate) const
{
	return Value(double(xValue), bExtrapolate);
}
std::vector<double> CPiecewisePolynomial::Value(const std::vector<double>& vdXValues, bool bExtrapolate) const
{
	std::vector<double> result(vdXValues.size());
	for (int i = 0; i < vdXValues.size(); i++)
		result[i] = Value(vdXValues[i], bExtrapolate);
	return result;
}
std::vector<double>  CPiecewisePolynomial::Value(const std::vector<float>& vdXValues, bool bExtrapolate) const
{
	auto doubles_xValues = std::vector<double>(vdXValues.begin(), vdXValues.end());
	return Value(doubles_xValues, bExtrapolate);
}
int CPiecewisePolynomial::IntervalIndex(const double xValue, bool bExtrapolate) const
{
	if (xValue < vdBreakPoints[0] || xValue > vdBreakPoints[NumIntervals()])
		if (bExtrapolate) return -1;
		else ITA_EXCEPT_INVALID_PARAMETER("xValue is out of bounds");
	for (int i = 1; i < vdBreakPoints.size(); i++) {
		if (vdBreakPoints[i] > xValue)
			return i - 1;
	}
	return NumIntervals()-1; //last possibility is xValue == last BreakPoint --> xValue in last interval
}

int CPiecewisePolynomial::IntervalIndex(const float xValue, bool bExtrapolate) const
{
	return IntervalIndex(double(xValue), bExtrapolate);
}

CPiecewisePolynomial CPiecewisePolynomial::Derivation() const
{
	const int iNewOrder = std::max(0, iOrder - 1);						// Minimum order is zero
	const int iNewNumCoefficients = std::max(1, NumCoefficients() - 1);	// At least one coefficient

	std::vector<double> vdNewCoeffs( NumIntervals() * iNewNumCoefficients, 0.0);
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

std::vector<double>::const_iterator CPiecewisePolynomial::CoefficientsOfInterval(const int idxInterval) const
{
	if (idxInterval < 0 || idxInterval >= NumIntervals())
		ITA_EXCEPT_INVALID_PARAMETER("Index for interval is out of bounds.");

	return vdCoefficients.begin() + idxInterval * NumCoefficients();
}

 