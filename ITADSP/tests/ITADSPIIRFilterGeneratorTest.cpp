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
 */


#include <ITAIIRFilterGenerator.h>
#include <ITAIIRCoefficients.h>
#include <ITAIIRUtils.h>

#include <ITAAudiofileWriter.h>
#include <ITAStringUtils.h>
#include <ITAStopWatch.h>
#include <ITASampleBuffer.h>
#include <ITASampleFrame.h>

#include <ITAThirdOctaveFIRFilterGenerator.h>

#include <iostream>

using namespace std;

const float g_fSampleRate = 44100;

int main( int, char** )
{
	ITABase::CFiniteImpulseResponse oIR;
	float fSampleRate;
	oIR.Load( "ITADSPIIRFilterGeneratorTest_IR_in.wav", fSampleRate );

	ITABase::CFiniteImpulseResponse oIR2( 1024, g_fSampleRate );
	CITAThirdOctaveFIRFilterGenerator oIRGenerator( oIR2.GetSampleRate(), oIR2.GetLength() );

	ITABase::CThirdOctaveGainMagnitudeSpectrum oMags;
	oMags.SetIdentity();
	oIRGenerator.GenerateFilter( oMags, oIR2.GetData() );

	ITADSP::CIIRCoefficients oYulewalkCoeffs( 4 );
	ITADSP::IIRFilterGenerator::Yulewalk( oIR, oYulewalkCoeffs );

#ifdef WITH_JSON_SUPPORT
	ITADSP::ExportIIRCoefficientsToJSON( "ITADSPIIRFilterGeneratorTest_yulewalk_coeffs.json", oYulewalkCoeffs );
#endif

	return 255;
}
