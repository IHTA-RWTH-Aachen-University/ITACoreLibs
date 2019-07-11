#include <ITAThirdOctaveFilterbankIIR.h>

//#include "ITAThirdOctaveFilterbankCoefficients.h"
#include "ITADSPThirdOctaveFilterbankIIRCoefficients.h"

#include <ITAFastMath.h>
#include <ITAStopWatch.h>
#include <ITAException.h>
#include <ITANumericUtils.h>

#include <cassert>

CITAThirdOctaveFilterbankIIR::CITAThirdOctaveFilterbankIIR( const double dSampleRate, const int iBlockLength )
	: m_dSampleRate( dSampleRate )
	, m_iBlockLength( iBlockLength )
	, m_nBandsInternal( ITADSPThirdOctaveFilterbankIIR::ITA_BIQUAD_FILTER_NUM_BANDS )
	, m_nBiquadsPerBand( ITADSPThirdOctaveFilterbankIIR::ITA_BIQUAD_FILTER_NUM_BIQUADS_PER_BAND )
{
	if( dSampleRate != ITADSPThirdOctaveFilterbankIIR::dSamplingFrequency )
		ITA_EXCEPT1( INVALID_PARAMETER, "Filterbank does not support this samplingrate" );

	if( m_nBandsInternal + 1 != ITABase::CThirdOctaveGainMagnitudeSpectrum::GetNumBands() )
		ITA_EXCEPT1( INVALID_PARAMETER, "Filterbank does not match third octave band number" );

	// Initialize biquads
	int nBiquads = m_nBandsInternal * m_nBiquadsPerBand;
	m_vBiquads.resize( nBiquads );
	for( int i = 0; i < m_nBandsInternal; i++ )
	{
		const std::vector< std::vector< float > >& vvfBandBiquads( ITADSPThirdOctaveFilterbankIIR::vvvfSOSMatrixCoefficients[ i ] );
		for( int j = 0; j < vvfBandBiquads.size(); j++ )
		{
			const std::vector< float >& vfBiquad( vvfBandBiquads[ j ] );
			CITABiquad& oBiquad( m_vBiquads[ i * m_nBiquadsPerBand + j ] );
			oBiquad.oParams.g = vfBiquad[ 0 ];
			//oBiquad.oParams.a0 = vfBiquad[ 1 ];
			oBiquad.oParams.a1 = vfBiquad[ 2 ];
			oBiquad.oParams.a2 = vfBiquad[ 3 ];
			oBiquad.oParams.b0 = vfBiquad[ 4 ];
			oBiquad.oParams.b1 = vfBiquad[ 5 ];
			oBiquad.oParams.b2 = vfBiquad[ 6 ];
		}
	}

	m_sfTempFilterBuf.Init( m_iBlockLength, true );
	m_pfTempOutputBuf.Init( m_iBlockLength, true );
}

int CITAThirdOctaveFilterbankIIR::GetLatency() const
{
	return 0;
}

void CITAThirdOctaveFilterbankIIR::SetMagnitudes( const ITABase::CThirdOctaveGainMagnitudeSpectrum& oMagnitudes, const bool bSmoothChangeover )
{
	CITAThirdOctaveFilterbankIIR::MagnitudeUpdate oUpdate;
	oUpdate.oMags = oMagnitudes;
	oUpdate.iBlendSamples = ( bSmoothChangeover ? 1 : 0 );
	m_vMagnitudesQueue.push( oUpdate );
}

void CITAThirdOctaveFilterbankIIR::Clear()
{
	for( size_t i = 0; i < m_vBiquads.size(); i++ )
		m_vBiquads[ i ].ClearAccumulators();
}

void CITAThirdOctaveFilterbankIIR::Process( const float* pfInputSamples, float* pfOutputSamples )
{
	assert( pfInputSamples != nullptr );
	assert( pfOutputSamples != nullptr );

	// Für Schleifen unten
	assert( m_nBiquadsPerBand >= 2 );

	const int iMaxBand = m_nBandsInternal - 1;
	const int iLastBandIndex = m_nBiquadsPerBand - 1;

	// Empty queue and use latest magnitude update
	CITAThirdOctaveFilterbankIIR::MagnitudeUpdate oLatestMagnitudeUpdate;
	bool bUpdateGains = false;
	while( m_vMagnitudesQueue.try_pop( oLatestMagnitudeUpdate ) )
		bUpdateGains = true;

	// Processing will first work through the biquads per band and then add samples target buffer at last biquad of band

	if( bUpdateGains )
	{
		bool bSwitchGains = ( oLatestMagnitudeUpdate.iBlendSamples == 0 );

		if( bSwitchGains )
		{
			for( int i = 0; i < iMaxBand; i++ )
			{
				m_vBiquads[ i*m_nBiquadsPerBand + 0 ].Process( pfInputSamples, m_sfTempFilterBuf.GetData(), m_iBlockLength );

				for( int j = 1; j < iLastBandIndex; j++ )
					m_vBiquads[ i*m_nBiquadsPerBand + j ].Process( m_sfTempFilterBuf.GetData(), m_sfTempFilterBuf.GetData(), m_iBlockLength );

				const float fGain = oLatestMagnitudeUpdate.oMags[ i ];
				const int iOutputWriteMode = ( i == 0 ? ITABase::MixingMethod::OVERWRITE : ITABase::MixingMethod::ADD );
				m_vBiquads[ i*m_nBiquadsPerBand + iLastBandIndex ].Process( m_sfTempFilterBuf.GetData(), m_pfTempOutputBuf.GetData(), m_iBlockLength, fGain, iOutputWriteMode );
			}
		}
		else
		{
			// Smooth gain changeover
			for( int i = 0; i < iMaxBand; i++ )
			{
				// Erster Biquad in der Sequenz: input => tmp
				m_vBiquads[ i*m_nBiquadsPerBand + 0 ].Process( pfInputSamples, m_sfTempFilterBuf.GetData(), m_iBlockLength );

				// Biquads dazwischen: tmp => tmp
				for( int j = 1; j < iLastBandIndex; j++ )
					m_vBiquads[ i*m_nBiquadsPerBand + j ].Process( m_sfTempFilterBuf.GetData(), m_sfTempFilterBuf.GetData(), m_iBlockLength );

				// Letztes Biquad mit Gain: tmp => output
				const float fGain1 = m_oMagnitudesInternal[ i ];
				const float fGain2 = oLatestMagnitudeUpdate.oMags[ i ];
				m_vBiquads[ i*m_nBiquadsPerBand + iLastBandIndex ].Process( m_sfTempFilterBuf.GetData(), m_pfTempOutputBuf.GetData(), m_iBlockLength, fGain1, fGain2, ( i == 0 ? ITABase::MixingMethod::OVERWRITE : ITABase::MixingMethod::ADD ) );
			}
		}

		m_oMagnitudesInternal = oLatestMagnitudeUpdate.oMags;
	}
	else
	{
		// No change in gains
		for( int i = 0; i < iMaxBand; i++ )
		{
			// Erster Biquad in der Sequenz: input => tmp
			m_vBiquads[ i*m_nBiquadsPerBand + 0 ].Process( pfInputSamples, m_sfTempFilterBuf.GetData(), m_iBlockLength );

			// Biquads dazwischen: tmp => tmp
			for( int j = 1; j < iLastBandIndex; j++ )
				m_vBiquads[ i*m_nBiquadsPerBand + j ].Process( m_sfTempFilterBuf.GetData(), m_sfTempFilterBuf.GetData(), m_iBlockLength );

			// Letztes Biquad mit Gain: tmp => output
			m_vBiquads[ i*m_nBiquadsPerBand + iLastBandIndex ].Process( m_sfTempFilterBuf.GetData(), m_pfTempOutputBuf.GetData(), m_iBlockLength, m_oMagnitudesInternal[ i ], ( i == 0 ? ITABase::MixingMethod::OVERWRITE : ITABase::MixingMethod::ADD ) );
		}
	}

	// Hand over output samples
	fm_copy( pfOutputSamples, m_pfTempOutputBuf.GetData(), m_iBlockLength );
}
