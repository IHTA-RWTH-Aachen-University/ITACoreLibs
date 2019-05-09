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

#include <iostream>

using namespace std;

const double g_dSampleRate = 44100;

int main( int, char** )
{
	ITADSP::CIIRCoefficients oCoeffs;
	oCoeffs.uiOrder = 4;

	ITABase::CFiniteImpulseResponse oIR;
	float fSampleRate;
	oIR.Load( "ITADSPIIRFilterGeneratorTest_IR_in.wav", fSampleRate );

	ITADSP::IIRFilterGenerator::Yulewalk( oIR, oCoeffs.uiOrder, oCoeffs );

#ifdef WITH_JSON_SUPPORT
	ITADSP::ExportIIRCoefficientsToJSON( "ITADSPIIRFilterTest_coeffs.json", oCoeffs );
#endif

	return 255;
}
