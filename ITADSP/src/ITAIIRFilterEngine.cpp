#include <ITAIIRFilterEngine.h>
#include <ITAException.h>
#include <ITABaseDefinitions.h>

#include <cassert>

CITAIIRFilterEngine::CITAIIRFilterEngine( unsigned int uiOrder )
{
	m_oCoeffs.InitializeOrder( uiOrder );
	m_vfAccumulator.resize( uiOrder );
	
	Reset();
}

void CITAIIRFilterEngine::Reset()
{
	SetCoefficientsToZero();
	ClearAccumulators();
}

unsigned int CITAIIRFilterEngine::GetOrder() const
{
	return (unsigned int) m_vfAccumulator.size();
}

void CITAIIRFilterEngine::SetCoefficientsToZero()
{
	m_oCoeffs.SetZero();
}

void CITAIIRFilterEngine::SetCoefficientsToIdentity()
{
	m_oCoeffs.SetIdentity();
}

void CITAIIRFilterEngine::SetCoefficients( const ITADSP::CIIRCoefficients& oCoefficients )
{
	assert( oCoefficients.uiOrder == GetOrder() );

	if( oCoefficients.uiOrder != m_oCoeffs.uiOrder )
		ITA_EXCEPT_INVALID_PARAMETER( "Order missmatch in coefficients" );

	if( oCoefficients.vfNumerator.size() != m_oCoeffs.vfNumerator.size() )
		ITA_EXCEPT_INVALID_PARAMETER( "Number of numerator does not match filter order" );

	if( oCoefficients.vfDenominator.size() != m_oCoeffs.vfDenominator.size() )
		ITA_EXCEPT_INVALID_PARAMETER( "Number of denominator does not match filter order" );

	m_oCoeffs.vfNumerator = oCoefficients.vfNumerator;
	m_oCoeffs.vfDenominator = oCoefficients.vfDenominator;
}

void CITAIIRFilterEngine::ClearAccumulators()
{
	for( size_t i = 0; i < m_vfAccumulator.size(); i++ )
		m_vfAccumulator[ i ] = 0.0f;
}

void CITAIIRFilterEngine::Process( const float* pfInputData, float* pfOutputData, const int iNumSamples )
{

	for( int i = 0; i < iNumSamples; i++ )
	{
		m_vfAccumulator.insert( m_vfAccumulator.begin(), pfInputData[i]); // v(n) = x(n), insert ith sample of input data at the start of the accumulator
		for (int j = 0; j < m_oCoeffs.vfDenominator.size(); j++) { //assumes that element 0 of the numerator coefficients is a1, rather than a0 (normalised to 1)
			m_vfAccumulator[ 0 ] -= m_oCoeffs.vfDenominator[ j ] * m_vfAccumulator[ j + 1 ]; //add to the current accumulator v(n) = v(n) - a(j)*v(j)
		}

		for( int j = 0; j < m_oCoeffs.vfNumerator.size(); j++ ) {
			pfOutputData[ i ] = m_oCoeffs.vfNumerator[ j ] * m_vfAccumulator[ j ]; //add output sample y(n) += b(j)*v(j) (note, default iOutput mode here set to OVERWRITE)
		}

		if( m_vfAccumulator.size() > m_oCoeffs.vfDenominator.size() ) //if the accumulator is larger than the filter order, delete the last element
			m_vfAccumulator.pop_back();
	}
	
	return;
}

void CITAIIRFilterEngine::Process( const float* pfInputData, float* pfOutputData, const int iNumSamples, const float fOutputGain, const int iOutputMode )
{

	if( iOutputMode == ITABase::MixingMethod::ADD )
	{
		for (int i = 0; i < iNumSamples; i++)
		{
			m_vfAccumulator.insert(m_vfAccumulator.begin(), pfInputData[i]); // v(n) = x(n), insert ith sample of input data at the start of the accumulator
			for( int j = 0; j < m_oCoeffs.vfDenominator.size(); j++ ) { //assumes that element 0 of the numerator coefficients is a1, rather than a0 (normalised to 1)
				m_vfAccumulator[ 0 ] -= m_oCoeffs.vfDenominator[ j ] * m_vfAccumulator[ j + 1 ]; //add to the current accumulator v(n) = v(n) - a(j)*v(j)
			}

			for( int j = 0; j < m_oCoeffs.vfNumerator.size(); j++ ) {
				pfOutputData[ i ] += m_oCoeffs.vfNumerator[ j ] * m_vfAccumulator[ j ]; //add output sample y(n) += b(j)*v(j)
			}

			if( m_vfAccumulator.size() > m_oCoeffs.vfDenominator.size() ) //if the accumulator is larger than the filter order, delete the last element
				m_vfAccumulator.pop_back();
		}
	}
	else if( iOutputMode == ITABase::MixingMethod::OVERWRITE )
	{
		for (int i = 0; i < iNumSamples; i++)
		{
			m_vfAccumulator.insert(m_vfAccumulator.begin(), pfInputData[i]); // v(n) = x(n), insert ith sample of input data at the start of the accumulator
			for( int j = 0; j < m_oCoeffs.vfDenominator.size(); j++ ) { //assumes that element 0 of the numerator coefficients is a1, rather than a0 (normalised to 1)
				m_vfAccumulator[ 0 ] -= m_oCoeffs.vfDenominator[ j ] * m_vfAccumulator[ j + 1 ]; //add to the current accumulator v(n) = v(n) - a(j)*v(j)
			}

			for( int j = 0; j < m_oCoeffs.vfNumerator.size(); j++ ) {
				pfOutputData[ i ] = m_oCoeffs.vfNumerator[ j ] * m_vfAccumulator[ j ]; //add output sample y(n) += b(j)*v(j)
			}

			if( m_vfAccumulator.size() > m_oCoeffs.vfDenominator.size() ) //if the accumulator is larger than the filter order, delete the last element
				m_vfAccumulator.pop_back();
		}
	}
	else
	{
		ITA_EXCEPT1( INVALID_PARAMETER, "Unrecognized output write mode in CITABiquad" );
	}

	return;
}




void CITAIIRFilterEngine::Process(const float* pfInputData, float* pfOutputData, const int iNumSamples, const float fOutputGain1, const float fOutputGain2, const int iOutputWriteMode)
{
	if (iNumSamples == 0)
		return;

	// Factor for linear gain
	const float fLinearGainFactor = (fOutputGain2 - fOutputGain1) / float(iNumSamples);

	if (iOutputWriteMode == ITABase::MixingMethod::ADD)
	{
		for (int i = 0; i < iNumSamples; i++)
		{
			const float fSampleGain = fOutputGain1 + i * fLinearGainFactor;

			m_vfAccumulator.insert(m_vfAccumulator.begin(), pfInputData[i]); // v(n) = x(n), insert ith sample of input data at the start of the accumulator
			for (int j = 0; j < m_oCoeffs.vfDenominator.size(); j++) { //assumes that element 0 of the numerator coefficients is a1, rather than a0 (normalised to 1)
				m_vfAccumulator[ 0 ] -= m_oCoeffs.vfDenominator[ j ] * m_vfAccumulator[ j + 1 ]; //add to the current accumulator v(n) = v(n) - a(j)*v(j)
			}

			for( int j = 0; j < m_oCoeffs.vfNumerator.size(); j++ ) {
				pfOutputData[ i ] += m_oCoeffs.vfNumerator[ j ] * m_vfAccumulator[ j ] * fSampleGain; //add output sample y(n) += b(j)*v(j)
			}

			if( m_vfAccumulator.size() > m_oCoeffs.vfDenominator.size() ) //if the accumulator is larger than the filter order, delete the last element
				m_vfAccumulator.pop_back();
		
		}

	}
	else if (iOutputWriteMode == ITABase::MixingMethod::OVERWRITE)
	{
		for (int i = 0; i < iNumSamples; i++)
		{
			const float fSampleGain = fOutputGain1 + i * fLinearGainFactor;

			m_vfAccumulator.insert(m_vfAccumulator.begin(), pfInputData[i]); // v(n) = x(n), insert ith sample of input data at the start of the accumulator
			for( int j = 0; j < m_oCoeffs.vfDenominator.size(); j++ ) { //assumes that element 0 of the numerator coefficients is a1, rather than a0 (normalised to 1)
				m_vfAccumulator[ 0 ] -= m_oCoeffs.vfDenominator[ j ] * m_vfAccumulator[ j + 1 ]; //add to the current accumulator v(n) = v(n) - a(j)*v(j)
			}

			for( int j = 0; j < m_oCoeffs.vfNumerator.size(); j++ ) {
				pfOutputData[ i ] = m_oCoeffs.vfNumerator[ j ] * m_vfAccumulator[ j ]; //add output sample y(n) += b(j)*v(j)
			}
			pfOutputData[i] *= fSampleGain;

			if( m_vfAccumulator.size() > m_oCoeffs.vfDenominator.size() ) //if the accumulator is larger than the filter order, delete the last element
				m_vfAccumulator.pop_back();
		}
	}
	else
	{
		ITA_EXCEPT1(INVALID_PARAMETER, "Unrecognized output write mode in CITABiquad");
	}

}