#include <ITAStatefulSmoothedGain.h>
#include <cassert>
#include <cstring>

ITA::DSP::StatefulSmoothedGain::StatefulSmoothedGain( double initialGain ) : m_currentGain( initialGain ), m_newGain( initialGain ) {}

void ITA::DSP::StatefulSmoothedGain::SetGain( double gain, bool forceInstant )
{
	m_newGain = gain;
	if (forceInstant)
		m_currentGain = m_newGain;
}

void ITA::DSP::StatefulSmoothedGain::Process( const ITASampleBuffer& inputBlock, ITASampleBuffer& outputBlock )
{
	if( &inputBlock != &outputBlock )
	{
		assert( inputBlock.GetLength( ) == outputBlock.GetLength( ) );
		std::memcpy( outputBlock.GetData( ), inputBlock.GetData( ), sizeof(float) * inputBlock.GetLength( ) );
	}

	if( m_newGain == m_currentGain )
	{
		ApplyConstantGain( outputBlock );
		return;
	}

	ApplyLinearInterpolatedGain( outputBlock );
	m_currentGain = m_newGain;
}

void ITA::DSP::StatefulSmoothedGain::Process( ITASampleBuffer& audioBlock )
{
	Process( audioBlock, audioBlock );
}

void ITA::DSP::StatefulSmoothedGain::ApplyConstantGain( ITASampleBuffer& audioBlock )
{
	for( int idx = 0; idx < audioBlock.GetLength( ); idx++ )
		audioBlock[idx] *= (float)m_newGain;
}

void ITA::DSP::StatefulSmoothedGain::ApplyLinearInterpolatedGain( ITASampleBuffer& audioBlock )
{
	const int nSamples       = audioBlock.GetLength( );
	const double deltaGain   = ( m_newGain - m_currentGain ) / (double)nSamples;
	double gainCurrentSample = m_currentGain;
	for( int idx = 0; idx < nSamples; idx++ )
	{
		audioBlock[idx] *= (float)gainCurrentSample;
		gainCurrentSample += deltaGain;
	}
}
