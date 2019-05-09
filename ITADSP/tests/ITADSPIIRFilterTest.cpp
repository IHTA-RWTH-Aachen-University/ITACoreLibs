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


#include <ITAIIRFilterEngine.h>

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
	std::vector< float > vfNominator = { 1, 0, 0, 0 };
	std::vector< float > vfDenominator = { 0.5, -0.5, 0 };

	unsigned int iOrder = 3;
	CITAIIRFilterEngine oIIRFilterEngine( iOrder );
	oIIRFilterEngine.SetParameters( vfNominator, vfDenominator );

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
