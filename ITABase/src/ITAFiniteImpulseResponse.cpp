#include <ITAFiniteImpulseResponse.h>

CITAFiniteImpulseResponse::CITAFiniteImpulseResponse()
	: m_fSampleRate( 0 )
{
}

CITAFiniteImpulseResponse::CITAFiniteImpulseResponse( const int iLength, const float fSampleRate, const bool bZeroInit /*= true */ )
	: ITASampleBuffer( iLength, bZeroInit )
	, m_fSampleRate( fSampleRate )
{
}

CITAFiniteImpulseResponse::CITAFiniteImpulseResponse( const CITAFiniteImpulseResponse* pSource )
{
	Init( pSource->GetLength(), pSource->GetSampleRate() );
	ITASampleBuffer::write( pSource, pSource->GetLength() );
}

CITAFiniteImpulseResponse::CITAFiniteImpulseResponse( const CITAFiniteImpulseResponse& sbSource )
{
	Init( sbSource.GetLength(), sbSource.GetSampleRate() );
	ITASampleBuffer::write( sbSource, sbSource.GetLength() );
}

void CITAFiniteImpulseResponse::Init( const int iLength, const float fSampleRate, const bool bZeroInit /*= true */ )
{
	m_fSampleRate = fSampleRate;
	ITASampleBuffer::Init( iLength, bZeroInit );
}

float CITAFiniteImpulseResponse::GetSampleRate() const
{
	return m_fSampleRate;
}

float CITAFiniteImpulseResponse::GetNyquistFrequency() const
{
	return GetSampleRate() / 2.0f;
}
