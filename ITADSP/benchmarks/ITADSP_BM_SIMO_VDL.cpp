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
 * Benchmark SIMO VDL I/O
 *
 */

#include <ITASIMOVariableDelayLine.h>

#include <ITAStringUtils.h>
#include <ITAAudiofileWriter.h>
#include <ITASampleBuffer.h>
#include <ITASampleFrame.h>
#include <ITAStopWatch.h>

#include <ITAStreamFunctionGenerator.h>
#include <ITAFileDataSource.h>
#include <ITAStreamInfo.h>


#include <iostream>
#include <math.h>
#include <vector>

using namespace std;

const unsigned int iBlockLength = 128;
const double dSampleRate = 44.1e3;
const float fMaxReservedDelaySamples = 5 * iBlockLength;
const float fSimulateSeconds = 10;
const float fInitialDelaySamples = 10 * 2 * iBlockLength - 1;
const int g_iNumCursors = 128;

const string sOutFilePath = "ITADSP_BM_SIMOVDL_out.wav";

int main( int, char** )
{

	ITAStreamFunctionGenerator sinesignal( 1, dSampleRate, iBlockLength, ITAStreamFunctionGenerator::SINE, 500.0f, 0.9f, true );

	ITADatasource* pIntputStream = &sinesignal;

	CITASIMOVariableDelayLine* pSIMOVDL = new CITASIMOVariableDelayLine( dSampleRate, iBlockLength, fMaxReservedDelaySamples, CITASIMOVariableDelayLine::CUBIC_SPLINE_INTERPOLATION );

	double dSamplerate = dSampleRate;
	unsigned int uiBlocklength = iBlockLength;
	unsigned int uiNumberOfFrames = ( unsigned int ) std::ceil( dSamplerate * fSimulateSeconds / ( float ) uiBlocklength );

	std::vector< int > viCursors;
	for( int i = 0; i < g_iNumCursors; i++ )
	{
		viCursors.push_back( pSIMOVDL->AddCursor() );
		pSIMOVDL->SetDelaySamples( viCursors[ i ], float( iBlockLength * ( 2 + i ) ) );
	}


	ITAAudiofileProperties props_out;
	props_out.iChannels = 1;
	props_out.dSampleRate = dSamplerate;
	props_out.eQuantization = ITAQuantization::ITA_FLOAT;
	props_out.eDomain = ITADomain::ITA_TIME_DOMAIN;
	props_out.iLength = uiNumberOfFrames * uiBlocklength;
	props_out.iChannels = pSIMOVDL->GetNumCursors();
	ITAAudiofileWriter* writer_out = ITAAudiofileWriter::create( sOutFilePath, props_out );

	ITAStreamInfo oState;

	ITASampleBuffer* psbInput = new ITASampleBuffer( uiBlocklength, true );
	ITASampleFrame* psfOutput = new ITASampleFrame( pSIMOVDL->GetNumCursors(), uiBlocklength, true );

	cout << "Processing ";

	ITAStopWatch swBenchmark;

	unsigned int n = 0;
	while( n < uiNumberOfFrames )
	{
		// Add new samples
		psbInput->write( pIntputStream->GetBlockPointer( 0, &oState ), uiBlocklength );

		pSIMOVDL->WriteBlock( psbInput );

		for( size_t i = 0; i < viCursors.size(); i++ )
		{
			const float fCurrentDelay = pSIMOVDL->GetCurrentDelaySamples( viCursors[ i ] );
			pSIMOVDL->SetDelaySamples( viCursors[ i ], fCurrentDelay + 1.0f ); // Keep Doppler ratio constant
		}

		swBenchmark.start();
		pSIMOVDL->ReadBlockAndIncrement( psfOutput );
		swBenchmark.stop();

		writer_out->write( psfOutput, uiBlocklength );
		n++;

		pIntputStream->IncrementBlockPointer();

		if( n % ( uiNumberOfFrames / 40 ) == 0 )
			cout << ".";
	}

	cout << " done." << endl;
	cout << "Output file: " << sOutFilePath << endl;
	cout << "Benchmark: " << swBenchmark << endl;

	delete writer_out;

	delete psbInput;
	delete psfOutput;

	return 255;
}
