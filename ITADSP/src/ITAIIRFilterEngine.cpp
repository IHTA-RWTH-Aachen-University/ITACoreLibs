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
	/* Biquad example:

	Local accumulators
	float z0, z1, z2;

	// Restore accumulators from last process call
	z1 = m_vfAccumulators[ 0 ];
	z2 = m_vfAccumulators[ 1 ];

	for( int i = 0; i < iNumSamples; i++ )
	{
		// w[n] = x[n] - a_1*w[n-1] - a_2*w[n-2]
		z0 = oParams.g * pfInputData[ i ] - oParams.a1 * z1 - oParams.a2 * z2;

		// y[n] = b_0*w[n] + b_1*w[n-1] + b_2*w[n-2]
		pfOutputData[ i ] = oParams.b0 * z0 + oParams.b1 * z1 + oParams.b2 * z2;

		// Shift accumulators
		z2 = z1;
		z1 = z0;
	}

	// Store accumulators for next process call
	m_vfAccumulators[ 0 ] = z1;
	m_vfAccumulators[ 1 ] = z2;

	*/

	return;
}

void CITAIIRFilterEngine::Process( const float* pfInputData, float* pfOutputData, const int iNumSamples, const float fOutputGain, const int iOutputMode )
{
	/* Biquad example:

	// Local accumulators
	float z0, z1, z2;

	z1 = m_vfAccumulators[ 0 ];
	z2 = m_vfAccumulators[ 1 ];

	if( iOutputMode == ITABase::MixingMethod::ADD )
	{
		for( int i = 0; i < iNumSamples; i++ )
		{
			z0 = oParams.g * pfInputData[ i ] - oParams.a1*z1 - oParams.a2*z2;
			pfOutputData[ i ] += ( oParams.b0*z0 + oParams.b1*z1 + oParams.b2*z2 ) * fOutputGain;

			// Shift accumulators
			z2 = z1;
			z1 = z0;
		}
	}
	else if( iOutputMode == ITABase::MixingMethod::OVERWRITE )
	{
		for( int i = 0; i < iNumSamples; i++ )
		{
			z0 = oParams.g*pfInputData[ i ] - oParams.a1*z1 - oParams.a2*z2;
			pfOutputData[ i ] = ( oParams.b0 * z0 + oParams.b1 * z1 + oParams.b2*z2 ) * fOutputGain;

			// Shift accumulators
			z2 = z1;
			z1 = z0;
		}
	}
	else
	{
		ITA_EXCEPT1( INVALID_PARAMETER, "Unrecognized output write mode in CITABiquad" );
	}

	// Store accumulators
	m_vfAccumulators[ 0 ] = z1;
	m_vfAccumulators[ 1 ] = z2;

	*/

	return;
}
