/*
 * ----------------------------------------------------------------
 *
 *		ITA core libs
 *		(c) Copyright Institute of Technical Acoustics (ITA)
 *		RWTH Aachen University, Germany, 2015-2019
 *
 * ----------------------------------------------------------------
 *				    ____  __________  _______
 *				   //  / //__   ___/ //  _   |
 *				  //  /    //  /    //  /_|  |
 *				 //  /    //  /    //  ___   |
 *				//__/    //__/    //__/   |__|
 *
 * ----------------------------------------------------------------
 *
 */

#include "ITAThirdOctaveFilterbankFIR.h"
#include <ITAUPConvolution.h>

#include <algorithm>

CITAThirdOctaveFilterbankFIR::CITAThirdOctaveFilterbankFIR( const double dSampleRate, const int iBlockLength )
	: m_pGenerator( nullptr )
	, m_pConvolver( nullptr )
{
	m_iBlocklength = iBlockLength;
	// [fwe] Hier wird die Filterlänge für Directivities festgelegt, jst: dont take too short lengths as the spline interp requires zero DC offset and will cut low freq amplitudes
	m_iGeneratorFilterLength = int( 4 * ceil( dSampleRate / ITABase::CThirdOctaveMagnitudeSpectrum::GetCenterFrequencies()[ 0 ] ) );
	m_vfFilter.resize( m_iGeneratorFilterLength );

	m_pGenerator = new CITAThirdOctaveFIRFilterGenerator( dSampleRate, m_iGeneratorFilterLength );

	m_iConvolutionFilterLength = ( std::max )( 128, iBlockLength );
	m_pConvolver = new ITAUPConvolution( iBlockLength, m_iConvolutionFilterLength );
	m_pConvolver->SetFilterExchangeFadingFunction( ITABase::FadingFunction::COSINE_SQUARE );
	m_pConvolver->SetFilterCrossfadeLength( 32 );

	SetIdentity( false );
}

CITAThirdOctaveFilterbankFIR::~CITAThirdOctaveFilterbankFIR()
{
	delete m_pGenerator;
	delete m_pConvolver;
}

void CITAThirdOctaveFilterbankFIR::SetIdentity( const bool bSmoothChangeover /*=true*/ )
{
	ITAUPFilter* pFilter = m_pConvolver->RequestFilter();
	int iLatency = m_pGenerator->GetLatency();
	assert( iLatency < m_iGeneratorFilterLength );
	fm_zero( &m_vfFilter[ 0 ], m_vfFilter.size() );
	m_vfFilter[ iLatency ] = 1;
	pFilter->Load( &m_vfFilter[ 0 ], ( std::min )( m_iGeneratorFilterLength, m_iConvolutionFilterLength ) );
	m_pConvolver->ExchangeFilter( pFilter, ( bSmoothChangeover ? ITABase::FadingFunction::COSINE_SQUARE : ITABase::FadingFunction::SWITCH ) );
	pFilter->Release();	// Auto-release
}

void CITAThirdOctaveFilterbankFIR::SetMagnitudes( const ITABase::CThirdOctaveGainMagnitudeSpectrum& oMags, const bool bSmoothChangeover /*= true*/ )
{
	m_pGenerator->GenerateFilter( oMags, &m_vfFilter[0], false );
	ITAUPFilter* pFilter = m_pConvolver->RequestFilter();
	int iRange = ( std::min )( m_iGeneratorFilterLength, m_iConvolutionFilterLength );
	int iShift = m_pGenerator->GetLatency() - iRange / 2;
	assert( iShift > 0 && iShift + iRange < m_iGeneratorFilterLength );
	pFilter->Load( &m_vfFilter[ iShift ], iRange );
	m_pConvolver->ExchangeFilter( pFilter, ( bSmoothChangeover ? ITABase::FadingFunction::COSINE_SQUARE : ITABase::FadingFunction::SWITCH ) );
	pFilter->Release();	// Auto-release
}

int CITAThirdOctaveFilterbankFIR::GetLatency() const
{
	return m_pGenerator->GetLatency();
}

void CITAThirdOctaveFilterbankFIR::Clear()
{
	m_pConvolver->clear();
	SetIdentity( true );
}

void CITAThirdOctaveFilterbankFIR::Process( const float* pfInputSamples, float* pfOutputSamples )
{
	m_pConvolver->Process( pfInputSamples, m_iBlocklength, pfOutputSamples, m_iBlocklength );
}