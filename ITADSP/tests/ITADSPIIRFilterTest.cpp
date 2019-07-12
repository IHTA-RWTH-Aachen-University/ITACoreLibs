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


#include <ITAIIRFilterEngine.h>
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
	oCoeffs.uiOrder = 2;
	oCoeffs.vfNumerator = { 1, 2, 1 };
	oCoeffs.vfDenominator = { 0.56f, 0.78f };
	oCoeffs.is_ARMA = true;

#ifdef WITH_JSON_SUPPORT
	ITADSP::ExportIIRCoefficientsToJSON( "ITADSPIIRFilterTest_coeffs.json", oCoeffs );
#endif

	CITAIIRFilterEngine oIIRFilterEngine( oCoeffs.uiOrder );
	oIIRFilterEngine.SetCoefficients( oCoeffs );

	ITASampleBuffer sbInput( 1024 );
	sbInput[ 0 ] = 1.0f;
	const float* pfIn = sbInput.GetData();
	int iSamples = sbInput.GetLength();

	ITASampleBuffer sbOutput( 1024 );
	float* pfOut = sbOutput.GetData();
	oIIRFilterEngine.Process( pfIn, pfOut, iSamples );

	std::string sFilePath = "ITADSPIIRFilterTest_out.wav";
	writeAudiofile( sFilePath, &sbOutput, g_dSampleRate );

	return 255;

}
