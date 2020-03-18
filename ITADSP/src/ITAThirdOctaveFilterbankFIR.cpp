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

CITAThirdOctaveFilterbankFIR::CITAThirdOctaveFilterbankFIR( const double dSampleRate, const int iBlockLength )
	: m_pfFilter( nullptr )
	, m_pGenerator( nullptr )
	, m_pConvolver( nullptr )
{
	m_iBlocklength = iBlockLength;
	// [fwe] Hier wird die Filterlänge für Directivities festgelegt
	m_iFilterLength = 128;
	m_pfFilter = fm_falloc( m_iFilterLength, true );

	m_pGenerator = new CITAThirdOctaveFIRFilterGenerator( dSampleRate, m_iFilterLength );

	m_pConvolver = new ITAUPConvolution( iBlockLength, m_iFilterLength );
	m_pConvolver->SetFilterExchangeFadingFunction( ITABase::FadingFunction::COSINE_SQUARE );
	m_pConvolver->SetFilterCrossfadeLength( 32 );

	SetIdentity( false );
}

CITAThirdOctaveFilterbankFIR::~CITAThirdOctaveFilterbankFIR()
{
	fm_free( m_pfFilter );
	delete m_pGenerator;
	delete m_pConvolver;
}

void CITAThirdOctaveFilterbankFIR::SetIdentity( const bool bSmoothChangeover /*=true*/ )
{
	ITAUPFilter* pFilter = m_pConvolver->RequestFilter();
	int iLatency = m_pGenerator->GetLatency();
	assert( iLatency < m_iFilterLength );
	fm_zero( m_pfFilter, m_iFilterLength );
	m_pfFilter[ iLatency ] = 1;
	pFilter->Load( m_pfFilter, m_iFilterLength );
	m_pConvolver->ExchangeFilter( pFilter, ( bSmoothChangeover ? ITABase::FadingFunction::COSINE_SQUARE : ITABase::FadingFunction::SWITCH ) );
	pFilter->Release();	// Auto-release
}

void CITAThirdOctaveFilterbankFIR::SetMagnitudes( const ITABase::CThirdOctaveGainMagnitudeSpectrum& oMags, const bool bSmoothChangeover /*= true*/ )
{
	m_pGenerator->GenerateFilter( oMags, m_pfFilter );
	ITAUPFilter* pFilter = m_pConvolver->RequestFilter();
	pFilter->Load( m_pfFilter, m_iFilterLength );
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