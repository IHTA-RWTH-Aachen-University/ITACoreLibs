#include <ITAAudioSample.h>
#include <ITAException.h>

#include <samplerate.h>

CITAAudioSample::CITAAudioSample( const float fSampleRate )
	: m_fSampleRate( fSampleRate )
{
}

CITAAudioSample::CITAAudioSample( const int iChannels, const int iLength, const float fSampleRate, const bool bZeroInit /*= true */ )
	: ITASampleFrame( iChannels, iLength, bZeroInit )
	, m_fSampleRate( fSampleRate )
{
}

CITAAudioSample::CITAAudioSample( const CITAAudioSample* pSource )
{
	Init( pSource->GetNumChannels(), pSource->GetLength(), pSource->GetSampleRate() );
	ITASampleFrame::write( pSource, pSource->GetLength() );
}

CITAAudioSample::CITAAudioSample( const CITAAudioSample& sfSource )
{
	Init( sfSource.GetNumChannels(), sfSource.GetLength(), sfSource.GetSampleRate() );
	ITASampleFrame::write( sfSource, sfSource.GetLength() );
}

void CITAAudioSample::Init( const int iNumChannels, const int iLength, const float fSampleRate, const bool bZeroInit /*= true */ )
{
	m_fSampleRate = fSampleRate;
	ITASampleFrame::Init( iNumChannels, iLength, bZeroInit );
}

void CITAAudioSample::Load( const ITASampleFrame& sfSource, const float fSourceSampleRate )
{
	if( fSourceSampleRate <= 0.0f )
		ITA_EXCEPT_INVALID_PARAMETER( "Source sample rate must be greater zero." );

	// Same sample rate
	if( fabs( fSourceSampleRate - m_fSampleRate ) < 1e-20 )
	{
		Init( sfSource.GetNumChannels(), sfSource.GetLength(), m_fSampleRate );
		ITASampleFrame::write( sfSource, sfSource.GetLength() );
		return;
	}

	const int iConverter = SRC_SINC_MEDIUM_QUALITY;
	int iSRCError;
	SRC_STATE* pSRC = src_new( iConverter, sfSource.GetNumChannels(), &iSRCError );
	if( pSRC == nullptr )
		ITA_EXCEPT_INVALID_PARAMETER( "Could not create sample rate converter, samplerate error was: " + std::to_string( iSRCError ) );

	const float fSRCRation = GetSampleRate() / fSourceSampleRate;

	SRC_DATA	src_data;
}

void CITAAudioSample::LoadWithSampleTypeConversion( const std::string& sFilePath )
{
	if( m_fSampleRate <= 0.0f )
		ITA_EXCEPT_INVALID_PARAMETER( "Invalid internal audio sample sampling rate" );

	double dSampleRate;
	ITASampleFrame sfRaw;
	sfRaw.Load( sFilePath, dSampleRate );

	if( double( GetSampleRate() ) != dSampleRate )
		Load( sfRaw, GetSampleRate() );
}

float CITAAudioSample::GetSampleRate() const
{
	return m_fSampleRate;
}
