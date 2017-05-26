#include <ITAFiniteImpulseResponse.h>

CITAFiniteImpulseResponse::CITAFiniteImpulseResponse()
	: m_dSampleRate( 0 )
{
}

CITAFiniteImpulseResponse::CITAFiniteImpulseResponse( const int iLength, const double dSampleRate, const bool bZeroInit /*= true */ )
	: ITASampleBuffer( iLength, bZeroInit )
	, m_dSampleRate( dSampleRate )
{
}

void CITAFiniteImpulseResponse::Init( const int iLength, const double dSampleRate, const bool bZeroInit /*= true */ )
{
	m_dSampleRate = dSampleRate;
	ITASampleBuffer::Init( iLength, bZeroInit );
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

double CITAFiniteImpulseResponse::GetSampleRate() const
{
	return m_dSampleRate;
}

double CITAFiniteImpulseResponse::GetNyquistFrequency() const
{
	return GetSampleRate() / 2.0f;
}
