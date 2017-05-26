#include <ITAMultichannelFiniteImpulseResponse.h>
#include <ITAException.h>

CITAMultichannelFiniteImpulseResponse::CITAMultichannelFiniteImpulseResponse()
	: m_dSampleRate( 0 )
{
}

CITAMultichannelFiniteImpulseResponse::CITAMultichannelFiniteImpulseResponse( const int iNumChannels, const int iLength, const double dSampleRate, const bool bZeroInit /*= true */ )
	: ITASampleFrame( iNumChannels, iLength, bZeroInit )
	, m_dSampleRate( dSampleRate )
{
}

CITAMultichannelFiniteImpulseResponse::CITAMultichannelFiniteImpulseResponse( const CITAMultichannelFiniteImpulseResponse* pSource )
{
	Init( pSource->channels(), pSource->GetLength(), pSource->GetSampleRate() );
	ITASampleFrame::write( pSource, pSource->GetLength() );
}

CITAMultichannelFiniteImpulseResponse::CITAMultichannelFiniteImpulseResponse( const CITAMultichannelFiniteImpulseResponse& sbSource )
{
	Init( sbSource.GetNumChannels(), sbSource.GetLength(), sbSource.GetSampleRate() );
	ITASampleFrame::write( sbSource, sbSource.GetLength() );
}

void CITAMultichannelFiniteImpulseResponse::Init( const int iNumChannels, const int iLength, const double dSampleRate, const bool bZeroInit /*= true */ )
{
	m_dSampleRate = dSampleRate;
	ITASampleFrame::Init( iNumChannels, iLength, bZeroInit );
}

double CITAMultichannelFiniteImpulseResponse::GetSampleRate() const
{
	return m_dSampleRate;
}

double CITAMultichannelFiniteImpulseResponse::GetNyquistFrequency() const
{
	return GetSampleRate() / 2.0f;
}

void CITAMultichannelFiniteImpulseResponse::LoadFromFile( const std::string& sFilePath )
{
	ITASampleFrame::Load( sFilePath, m_dSampleRate );
}

void CITAMultichannelFiniteImpulseResponse::StoreToFile( const std::string& sFilePath ) const
{
	if( GetNumChannels() <= 0 || GetSampleRate() <= 0.0f )
		ITA_EXCEPT1( INVALID_PARAMETER, "Trying to store a multichannel FIR filter with no channels or invalid sampling rate" );

	ITASampleFrame::Store( sFilePath, GetSampleRate() );
}
