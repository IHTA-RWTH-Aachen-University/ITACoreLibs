#include <ITAAudioSample.h>
#include <ITAException.h>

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

CITAAudioSample::CITAAudioSample( const CITAAudioSample& sbSource )
{
 	Init( sbSource.GetNumChannels(), sbSource.GetLength(), sbSource.GetSampleRate() );
	ITASampleFrame::write( sbSource, sbSource.GetLength() );
}

void CITAAudioSample::Init( const int iNumChannels, const int iLength, const float fSampleRate, const bool bZeroInit /*= true */ )
{
	m_fSampleRate = fSampleRate;
	ITASampleFrame::Init( iNumChannels, iLength, bZeroInit );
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
