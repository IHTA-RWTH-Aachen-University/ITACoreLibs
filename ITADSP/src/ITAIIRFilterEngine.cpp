#include <ITAIIRFilterEngine.h>
#include <ITAException.h>
#include <ITABaseDefinitions.h>

CITAIIRFilterEngine::CITAIIRFilterEngine( unsigned int iOrdner )
{
	m_vfNumerator.resize( iOrdner + 1 );
	m_vfDenominator.resize( iOrdner );
	m_vfAccumulator.resize( iOrdner );
	
	Reset();
}

void CITAIIRFilterEngine::Reset()
{
	SetParametersToZero();
	ClearAccumulators();
}

void CITAIIRFilterEngine::SetParametersToZero()
{
	for( size_t i = 0; i < m_vfNumerator.size(); i++ )
		m_vfNumerator[ i ] = 0.0f;
	for( size_t i = 0; i < m_vfDenominator.size(); i++ )
		m_vfDenominator[ i ] = 0.0f;
}

void CITAIIRFilterEngine::SetParametersToIdentity()
{
	SetParametersToZero();
	m_vfNumerator[ 0 ] = 1.0f;
}

void CITAIIRFilterEngine::SetParameters( const std::vector< float >& vfNumerator, const std::vector< float >& vfDenominator )
{
	if( vfNumerator.size() != m_vfNumerator.size() )
		ITA_EXCEPT_INVALID_PARAMETER( "Number of numerator does not match filter order" );

	if( vfDenominator.size() != m_vfDenominator.size() )
		ITA_EXCEPT_INVALID_PARAMETER( "Number of denominator does not match filter order" );

	m_vfNumerator = vfNumerator;
	m_vfDenominator = vfDenominator;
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
		for (int j = 0; j < m_vfDenominator.size(); j++) { //assumes that element 0 of the numerator coefficients is a1, rather than a0 (normalised to 1)
			m_vfAccumulator[0] -= m_vfDenominator[j] * m_vfAccumulator[ j + 1]; //add to the current accumulator v(n) = v(n) - a(j)*v(j)
		}

		for (int j = 0; j < m_vfNumerator.size(); j++) {
			pfOutputData[i] = m_vfNumerator[j] * m_vfAccumulator[j]; //add output sample y(n) += b(j)*v(j) (note, default iOutput mode here set to OVERWRITE)
		}

		if (m_vfAccumulator.size() > m_vfDenominator.size()) //if the accumulator is larger than the filter order, delete the last element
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
			for (int j = 0; j < m_vfDenominator.size(); j++) { //assumes that element 0 of the numerator coefficients is a1, rather than a0 (normalised to 1)
				m_vfAccumulator[0] -= m_vfDenominator[j] * m_vfAccumulator[j + 1]; //add to the current accumulator v(n) = v(n) - a(j)*v(j)
			}

			for (int j = 0; j < m_vfNumerator.size(); j++) {
				pfOutputData[i] += m_vfNumerator[j] * m_vfAccumulator[j]; //add output sample y(n) += b(j)*v(j)
			}

			if (m_vfAccumulator.size() > m_vfDenominator.size()) //if the accumulator is larger than the filter order, delete the last element
				m_vfAccumulator.pop_back();
		}
	}
	else if( iOutputMode == ITABase::MixingMethod::OVERWRITE )
	{
		for (int i = 0; i < iNumSamples; i++)
		{
			m_vfAccumulator.insert(m_vfAccumulator.begin(), pfInputData[i]); // v(n) = x(n), insert ith sample of input data at the start of the accumulator
			for (int j = 0; j < m_vfDenominator.size(); j++) { //assumes that element 0 of the numerator coefficients is a1, rather than a0 (normalised to 1)
				m_vfAccumulator[0] -= m_vfDenominator[j] * m_vfAccumulator[j + 1]; //add to the current accumulator v(n) = v(n) - a(j)*v(j)
			}

			for (int j = 0; j < m_vfNumerator.size(); j++) {
				pfOutputData[i] = m_vfNumerator[j] * m_vfAccumulator[j]; //add output sample y(n) += b(j)*v(j)
			}

			if (m_vfAccumulator.size() > m_vfDenominator.size()) //if the accumulator is larger than the filter order, delete the last element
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
			for (int j = 0; j < m_vfDenominator.size(); j++) { //assumes that element 0 of the numerator coefficients is a1, rather than a0 (normalised to 1)
				m_vfAccumulator[0] -= m_vfDenominator[j] * m_vfAccumulator[j + 1]; //add to the current accumulator v(n) = v(n) - a(j)*v(j)
			}

			for (int j = 0; j < m_vfNumerator.size(); j++) {
				pfOutputData[i] += m_vfNumerator[j] * m_vfAccumulator[j] * fSampleGain; //add output sample y(n) += b(j)*v(j)
			}

			if (m_vfAccumulator.size() > m_vfDenominator.size()) //if the accumulator is larger than the filter order, delete the last element
				m_vfAccumulator.pop_back();
		
		}

	}
	else if (iOutputWriteMode == ITABase::MixingMethod::OVERWRITE)
	{
		for (int i = 0; i < iNumSamples; i++)
		{
			const float fSampleGain = fOutputGain1 + i * fLinearGainFactor;

			m_vfAccumulator.insert(m_vfAccumulator.begin(), pfInputData[i]); // v(n) = x(n), insert ith sample of input data at the start of the accumulator
			for (int j = 0; j < m_vfDenominator.size(); j++) { //assumes that element 0 of the numerator coefficients is a1, rather than a0 (normalised to 1)
				m_vfAccumulator[0] -= m_vfDenominator[j] * m_vfAccumulator[j + 1]; //add to the current accumulator v(n) = v(n) - a(j)*v(j)
			}

			for (int j = 0; j < m_vfNumerator.size(); j++) {
				pfOutputData[i] = m_vfNumerator[j] * m_vfAccumulator[j]; //add output sample y(n) += b(j)*v(j)
			}
			pfOutputData[i] *= fSampleGain;

			if (m_vfAccumulator.size() > m_vfDenominator.size()) //if the accumulator is larger than the filter order, delete the last element
				m_vfAccumulator.pop_back();
		}
	}
	else
	{
		ITA_EXCEPT1(INVALID_PARAMETER, "Unrecognized output write mode in CITABiquad");
	}

}