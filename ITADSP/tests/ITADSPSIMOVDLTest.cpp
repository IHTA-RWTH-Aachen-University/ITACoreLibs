#include <ITASIMOVariableDelayLine.h>

#include <ITAStringUtils.h>
#include <ITAAudiofileWriter.h>
#include <ITASampleBuffer.h>
#include <ITASampleFrame.h>

#include <ITAStreamFunctionGenerator.h>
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

int main( int, char** )
{

	ITAStreamFunctionGenerator sinesignal( 1, dSampleRate, iBlockLength, ITAStreamFunctionGenerator::SINE, 500.0f, 0.9f, true );

	CITASIMOVariableDelayLine* pSIMOVDL = new CITASIMOVariableDelayLine( dSampleRate, iBlockLength, fMaxReservedDelaySamples, CITASIMOVariableDelayLine::SWITCH );


	double dSamplerate = dSampleRate;
	unsigned int uiBlocklength = iBlockLength;
	unsigned int uiNumberOfFrames = ( unsigned int ) std::ceil( dSamplerate * fSimulateSeconds / ( float ) uiBlocklength );

	int iCursor1 = pSIMOVDL->AddCursor();
	pSIMOVDL->SetDelaySamples( iCursor1, float( uiBlocklength * 2 ) );

	int iCursor2 = pSIMOVDL->AddCursor();
	pSIMOVDL->SetDelaySamples( iCursor2, float( uiBlocklength * 3 ) );

	ITAAudiofileProperties props_in;
	props_in.iChannels = 1;
	props_in.dSampleRate = dSamplerate;
	props_in.eQuantization = ITAQuantization::ITA_FLOAT;
	props_in.eDomain = ITADomain::ITA_TIME_DOMAIN;
	props_in.iLength = uiNumberOfFrames * uiBlocklength;
	ITAAudiofileWriter* writer_in = ITAAudiofileWriter::create( "SIMOVDL_in.wav", props_in );
	ITAAudiofileProperties props_out( props_in );
	props_out.iChannels = pSIMOVDL->GetNumCursors();
	ITAAudiofileWriter* writer_out = ITAAudiofileWriter::create( "SIMOVDL_out.wav", props_out );

	ITAStreamInfo oState;

	ITASampleBuffer* psbInput = new ITASampleBuffer( uiBlocklength, true );
	ITASampleFrame* psfOutput = new ITASampleFrame( pSIMOVDL->GetNumCursors(), uiBlocklength, true );

	unsigned int n = 0;
	while( n < uiNumberOfFrames )
	{
		// Add new samples
		psbInput->write( sinesignal.GetBlockPointer( 0, &oState ), uiBlocklength );
		pSIMOVDL->WriteBlock( psbInput );

		pSIMOVDL->ReadBlock( psfOutput );

		std::vector<float*> pIn;
		pIn.push_back( psbInput->data() );
		writer_in->write( uiBlocklength, pIn );
		writer_out->write( psfOutput, uiBlocklength );
		n++;

		sinesignal.IncrementBlockPointer();
	}

	delete writer_in;
	delete writer_out;

	delete psbInput;
	delete psfOutput;

	return 255;
}
