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

#include <ITAFilterbankIIR.h>

#include <ITAAudiofileWriter.h>
#include <ITAStringUtils.h>
#include <ITAStopWatch.h>
#include <ITASampleBuffer.h>
#include <ITASampleFrame.h>

#include <ITAStreamFunctionGenerator.h>
#include <ITAFileDataSource.h>
#include <ITAStreamInfo.h>

#include <iostream>

using namespace std;

const double g_dSampleRate = 44100;
const int g_iBlockLength = 128;
const int uiNumberOfFrames = 100;
const std::string sInFilePath = "";
const std::string sOutFilePath = "IIR_out.wav";

void TestFilterbankIIR();

int main( int, char** )
{
	TestFilterbankIIR();
	return 255;
}

void TestFilterbankIIR()
{
	ITAStreamFunctionGenerator sinesignal( 1, g_dSampleRate, g_iBlockLength, ITAStreamFunctionGenerator::SINE, 500.0f, 0.9f, true );

	CITAFilterbankIIR* pFilterbank = CITAFilterbankIIR::Create();

	ITAAudiofileProperties props_in;
	props_in.iChannels = 1;
	props_in.dSampleRate = g_dSampleRate;
	props_in.eQuantization = ITAQuantization::ITA_FLOAT;
	props_in.eDomain = ITADomain::ITA_TIME_DOMAIN;
	props_in.iLength = uiNumberOfFrames * g_iBlockLength;
	ITAAudiofileWriter* writer_in = ITAAudiofileWriter::create( sInFilePath, props_in );
	ITAAudiofileProperties props_out( props_in );
	props_out.iChannels = 1;
	ITAAudiofileWriter* writer_out = ITAAudiofileWriter::create( sOutFilePath, props_out );

	ITAStreamInfo oState;

	ITASampleBuffer* psbInput = new ITASampleBuffer( g_iBlockLength, true );
	ITASampleFrame* psfOutput = new ITASampleFrame( 1, g_iBlockLength, true );

	cout << "Input file: " << sInFilePath << endl;
	cout << "Processing ";

	unsigned int n = 0;
	while( n < uiNumberOfFrames )
	{
		// Add new samples
		psbInput->write( sinesignal.GetBlockPointer( 0, &oState ), g_iBlockLength );
		pFilterbank->Process( psbInput->GetData(), (*psfOutput)[0].GetData(), g_iBlockLength );

		std::vector< float* > pIn;
		pIn.push_back( psbInput->data() );
		writer_in->write( g_iBlockLength, pIn );
		writer_out->write( psfOutput, g_iBlockLength );
		n++;

		sinesignal.IncrementBlockPointer();

		if( n % ( uiNumberOfFrames / 40 ) == 0 )
			cout << ".";
	}

	cout << " done." << endl;
	cout << "Output file: " << sOutFilePath << endl;

	delete writer_in;
	delete writer_out;

	delete pFilterbank;
}
