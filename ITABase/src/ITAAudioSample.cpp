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

void CITAAudioSample::Load( const CITAAudioSample& oSource )
{
	Load( oSource, oSource.GetSampleRate() );
}


float CITAAudioSample::GetSampleRate() const
{
	return m_fSampleRate;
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

	const float fSRCRation = GetSampleRate() / fSourceSampleRate;
	const int iTargetLength = (int) ceil( sfSource.GetLength() * fSRCRation ); // @tbd test!
	Init( sfSource.GetNumChannels(), iTargetLength, m_fSampleRate );

	const int iConverter = SRC_SINC_MEDIUM_QUALITY;
	for( int i = 0; i < sfSource.GetNumChannels(); i++ )
	{
		int iSRCError;
		SRC_STATE* pSRCStace = src_new( iConverter, sfSource.GetNumChannels(), &iSRCError );
		if( pSRCStace == nullptr )
			ITA_EXCEPT_INVALID_PARAMETER( "Could not create sample rate converter, samplerate error was: " + std::string( src_strerror( iSRCError ) ) );
		
		SRC_DATA oSRCData;
		oSRCData.data_in = sfSource[ i ].GetData();
		oSRCData.data_out = ( *this )[ i ].GetData();
		oSRCData.input_frames = 1;
		oSRCData.output_frames = 1;
		oSRCData.src_ratio = fSRCRation;
		if( ( iSRCError = src_process( pSRCStace, &oSRCData ) ) != 0 )
			ITA_EXCEPT_INVALID_PARAMETER( "Could not convert sample rate: " + std::string( src_strerror( iSRCError ) ) );

		src_delete( pSRCStace );
	}
}