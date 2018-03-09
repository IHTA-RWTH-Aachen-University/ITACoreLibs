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
#include <ITAConfigUtils.h>

#include <ITAStreamFunctionGenerator.h>
#include <ITAFileDataSource.h>
#include <ITAStreamInfo.h>


#include <iostream>
#include <math.h>
#include <vector>

using namespace std;
const std::string sBMFilePath = "ITADSP_BM_SIMO_VDL.ini";

struct ParameterSet
{
	unsigned int iBlockLength;
	double dSampleRate;
	float fMaxReservedDelaySamples;
	float fInitialDelaySamples;
	int iNumCursors;
	string sWAVOutFilePath;
	int iInterpolationType;
	int iNumFrames;
	float fDelayIncrementSample;

	inline ParameterSet()
	{
		iBlockLength = 32;
		dSampleRate = 44.1e3;
		fMaxReservedDelaySamples = 100 * iBlockLength;
		fInitialDelaySamples = 10 * 2 * iBlockLength - 1;
		iNumCursors = 256;
		sWAVOutFilePath = "ITADSP_BM_SIMOVDL_L32.wav";
		iInterpolationType = CITASIMOVariableDelayLine::CUBIC_SPLINE_INTERPOLATION;
		iNumFrames = 1e6;
		fDelayIncrementSample = 1.0f;
	};

	inline void WriteToINIFile( const std::string& sSection ) const
	{
		INIFileWriteDouble( sBMFilePath, sSection, "SampleRate", dSampleRate );
		INIFileWriteDouble( sBMFilePath, sSection, "BlockTimeSeconds", iBlockLength / dSampleRate );
		INIFileWriteString( sBMFilePath, sSection, "BlockTime", timeToString( iBlockLength / dSampleRate ) );
	};
};

void run_benchmark( const ParameterSet&, const std::string& );

int main( int, char** )
{
	cout << "Starting single-input multiple-output variable delay line benchmark" << endl;

	ParameterSet pm;
	pm.iNumFrames = 100;

	// 32 samples block length
	pm.iBlockLength = 32;
	pm.fDelayIncrementSample = 1.0f;
	run_benchmark( pm, "Benchmark_L32_stretch_p1" );
	pm.fDelayIncrementSample = 2.0f;
	run_benchmark( pm, "Benchmark_L32_stretch_p2" );
	pm.fDelayIncrementSample = 4.0f;
	run_benchmark( pm, "Benchmark_L32_stretch_p4" );
	pm.fDelayIncrementSample = 8.0f;
	run_benchmark( pm, "Benchmark_L32_stretch_p8" );
	pm.fDelayIncrementSample = 16.0f;
	run_benchmark( pm, "Benchmark_L32_stretch_p16" );
	pm.fDelayIncrementSample = -1.0f;
	run_benchmark( pm, "Benchmark_L32_stretch_n1" );
	pm.fDelayIncrementSample = -2.0f;
	run_benchmark( pm, "Benchmark_L32_stretch_n2" );
	pm.fDelayIncrementSample = -4.0f;
	run_benchmark( pm, "Benchmark_L32_stretch_n4" );
	pm.fDelayIncrementSample = -8.0f;
	run_benchmark( pm, "Benchmark_L32_stretch_n8" );
	pm.fDelayIncrementSample = -16.0f;
	run_benchmark( pm, "Benchmark_L32_stretch_n16" );

	// 64 samples block length
	pm.iBlockLength = 64;
	pm.fDelayIncrementSample = 1.0f;
	run_benchmark( pm, "Benchmark_L64_stretch_p1" );

	cout << "Done." << endl;

	return 255;
}

void run_benchmark( const ParameterSet& pm, const std::string& sName )
{
	pm.WriteToINIFile( sName );

	ITAStreamFunctionGenerator sinesignal( 1, pm.dSampleRate, pm.iBlockLength, ITAStreamFunctionGenerator::SINE, 500.0f, 0.9f, true );
	ITADatasource* pIntputStream = &sinesignal;
	CITASIMOVariableDelayLine* pSIMOVDL = new CITASIMOVariableDelayLine( pm.dSampleRate, pm.iBlockLength, pm.fMaxReservedDelaySamples, pm.iInterpolationType );
	
	std::vector< int > viCursors;
	for( int i = 0; i < pm.iNumCursors; i++ )
	{
		viCursors.push_back( pSIMOVDL->AddCursor() );
		pSIMOVDL->SetDelaySamples( viCursors[ i ], float( pm.iBlockLength * ( 50 + i ) ) );
	}


	ITAAudiofileProperties props_out;
	props_out.iChannels = 1;
	props_out.dSampleRate = pm.dSampleRate;
	props_out.eQuantization = ITAQuantization::ITA_FLOAT;
	props_out.eDomain = ITADomain::ITA_TIME_DOMAIN;
	props_out.iLength = pm.iNumFrames * ( unsigned int ) ( pm.iBlockLength );
	props_out.iChannels = 1;
	ITAAudiofileWriter* writer_out = ITAAudiofileWriter::create( pm.sWAVOutFilePath, props_out );

	ITAStreamInfo oState;

	ITASampleBuffer* psbInput = new ITASampleBuffer( pm.iBlockLength, true );
	ITASampleFrame* psfOutput = new ITASampleFrame( pSIMOVDL->GetNumCursors(), pm.iBlockLength, true );
	ITASampleFrame sfTemp( 1, pm.iBlockLength, true );
	
	ITAStopWatch swBenchmark;

	unsigned int n = 0;
	while( n < pm.iNumFrames )
	{
		// Add new samples
		psbInput->write( pIntputStream->GetBlockPointer( 0, &oState ), pm.iBlockLength );

		pSIMOVDL->WriteBlock( psbInput );

		for( size_t i = 0; i < viCursors.size(); i++ )
		{
			const float fCurrentDelay = pSIMOVDL->GetCurrentDelaySamples( viCursors[ i ] );
			pSIMOVDL->SetDelaySamples( viCursors[ i ], fCurrentDelay + pm.fDelayIncrementSample ); // Keep Doppler ratio constant
		}

		swBenchmark.start();
		pSIMOVDL->ReadBlockAndIncrement( psfOutput );
		swBenchmark.stop();

		sfTemp.zero();
		for( int i = 0; i < psfOutput->GetNumChannels(); i++ )
			sfTemp[0].add_buf( ( *psfOutput )[ i ] );

		writer_out->write( &sfTemp, sfTemp.GetLength() );
		n++;

		pIntputStream->IncrementBlockPointer();

		if( n % ( pm.iNumFrames / 100 ) == 0 )
			cout << ".";
	}

	delete writer_out;

	delete psbInput;
	delete psfOutput;
}
