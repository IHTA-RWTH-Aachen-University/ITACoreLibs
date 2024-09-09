#include <ITAStatefulSmoothedGain.h>
#include <cassert>
#include <cstring>

ITA::DSP::StatefulSmoothedGain::StatefulSmoothedGain( double initialGain, FadingFunction::FadingFunction fadingFunction )
    : m_currentGain( initialGain )
    , m_newGain( initialGain )
    , m_fadingFunction( fadingFunction )
{
}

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

	ApplyInterpolatedGain( outputBlock );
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

void ITA::DSP::StatefulSmoothedGain::ApplyInterpolatedGain( ITASampleBuffer& audioBlock )
{
	const auto fadingDirection = m_newGain > m_currentGain ? FadingFunction::FadingSign::FADE_IN : FadingFunction::FadingSign::FADE_OUT;
	const int nSamples       = audioBlock.GetLength( );
	for( int idx = 0; idx < nSamples; idx++ )
	{
		audioBlock[idx] *= FadingFunction::fading_func( static_cast<float>(idx) / nSamples, fadingDirection, m_fadingFunction );
	}
}
