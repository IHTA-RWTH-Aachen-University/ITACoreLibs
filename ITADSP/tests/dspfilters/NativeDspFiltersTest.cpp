/*
 * ----------------------------------------------------------------
 *
 *		ITA core libs
 *		(c) Copyright Institute of Technical Acoustics (ITA)
 *		RWTH Aachen University, Germany, 2015-2017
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
 * Testing DspFilters library.
 *
 */

#include <DspFilters/Butterworth.h>

#include <ITAFiniteImpulseResponse.h>

#include <cassert>
#include <iostream>
#include <cmath>
#include <vector>

using namespace std;
using namespace Dsp;
using namespace ITABase;

float fSampleRate = 44100.0f;
const int iOrder = 10;
const int iChannels = 1;
int iFilterLength = ( int ) pow( 2, 12 );

void manual_low_pass_1kHz();
void manual_high_pass_1kHz();
void manual_band_pass_1kHz();
void tri_band();

int main( int, char** )
{
	manual_low_pass_1kHz();
	manual_high_pass_1kHz();
	manual_band_pass_1kHz();

	tri_band();

	return 255;
}

void manual_low_pass_1kHz()
{
	SimpleFilter< Butterworth::LowPass< iOrder >, iChannels > oBandPassFilter;

	float fCuttoffFrequency = 1000.0f;
	oBandPassFilter.setup( iOrder, fSampleRate, fCuttoffFrequency );

	CFiniteImpulseResponse oDirac( iFilterLength, fSampleRate );
	oDirac.SetDirac();

	float* pf = oDirac.GetData();
	oBandPassFilter.process( iFilterLength, &pf );

	oDirac.Store( "NativeDspFiltersTest_IR_LP_1kHz.wav" );
}

void manual_high_pass_1kHz()
{
	SimpleFilter< Butterworth::HighPass< iOrder >, iChannels > oBandPassFilter;

	float fCuttoffFrequency = 1000.0f;
	oBandPassFilter.setup( iOrder, fSampleRate, fCuttoffFrequency );

	CFiniteImpulseResponse oDirac( iFilterLength, fSampleRate );
	oDirac.SetDirac();

	float* pf = oDirac.GetData();
	oBandPassFilter.process( iFilterLength, &pf );

	oDirac.Store( "NativeDspFiltersTest_IR_HP_1kHz.wav" );
}

void manual_band_pass_1kHz()
{
	SimpleFilter< Butterworth::BandPass< iOrder >, iChannels > oBandPassFilter;

	float fCenterFrequency = 1000.0f;
	float fBandWidth = fCenterFrequency * ( float ) ( sqrt( 2 ) - 1 / sqrt( 2 ) );
	oBandPassFilter.setup( iOrder, fSampleRate, fCenterFrequency, fBandWidth );

	CFiniteImpulseResponse oDirac( iFilterLength, fSampleRate );
	oDirac.SetDirac();

	float* pf = oDirac.GetData();
	oBandPassFilter.process( iFilterLength, &pf );

	oDirac.Store( "NativeDspFiltersTest_IR_BP_1kHz.wav" );
}

void tri_band()
{
	float fLowerFrequencyCuttoff = 330.0f;
	float fHigherFrequencyCuttoff = 3900.0f;
	float fMidCenterFrequency = 2300.0f;
	float fMidBandWidth = 4000;

	SimpleFilter< Butterworth::LowPass< iOrder >, iChannels > oLPF;
	oLPF.setup( iOrder, fSampleRate, fLowerFrequencyCuttoff );

	SimpleFilter< Butterworth::HighPass< iOrder >, iChannels > oHPF;
	oHPF.setup( iOrder, fSampleRate, fHigherFrequencyCuttoff );

	SimpleFilter< Butterworth::BandPass< iOrder >, iChannels > oBPF;
	assert( fMidBandWidth > 0 );
	oBPF.setup( iOrder, fSampleRate, fMidCenterFrequency, fMidBandWidth );

	CFiniteImpulseResponse oIR( iFilterLength, fSampleRate );

	oIR.SetDirac();
	float* pf = oIR.GetData();
	oLPF.process( iFilterLength, &pf );
	oIR.Store( "NativeDspFiltersTest_IR_Triband_Low.wav" );

	oIR.SetDirac();
	pf = oIR.GetData();
	oBPF.process( iFilterLength, &pf );
	oIR.Store( "NativeDspFiltersTest_IR_Triband_Mid.wav" );

	oIR.SetDirac();
	pf = oIR.GetData();
	oHPF.process( iFilterLength, &pf );
	oIR.Store( "NativeDspFiltersTest_IR_Triband_High.wav" );
}