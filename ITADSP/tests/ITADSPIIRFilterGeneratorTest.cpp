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
#include <ITAIIRFilterEngine.h>

#include <ITAAudiofileWriter.h>
#include <ITAStringUtils.h>
#include <ITAStopWatch.h>
#include <ITASampleBuffer.h>
#include <ITASampleFrame.h>

#include <ITAThirdOctaveFIRFilterGenerator.h>

#include <iostream>
#include <ccomplex>
#include <memory>

using namespace std;

const float g_fSampleRate = 44100;

int main(int, char**)
{
	//Load an target impulse response from file (oIR)
	ITABase::CFiniteImpulseResponse oIR;
	float fSampleRate;
	//oIR.Load( "ITADSPIIRFilterGeneratorTest_IR_in.wav", fSampleRate );
	oIR.Load("ITADSPIIRFilterTest_out.wav", fSampleRate);

	int filter_order = 4;

	//Generate an impulse response (oIR2) from frequency third octave magnitude data
	ITABase::CFiniteImpulseResponse oIR2(1024, g_fSampleRate);
	CITAThirdOctaveFIRFilterGenerator oIRGenerator(oIR2.GetSampleRate(), oIR2.GetLength());

	ITABase::CThirdOctaveGainMagnitudeSpectrum oMags;
	//oMags.SetIdentity();
	vector<float> Magnitudes = { 0.02f,0.02f,0.02f,0.0233333f,0.0266667f,0.03f,0.03f,0.03f,0.03f,0.03f,0.03f,0.03f,0.03f,0.03f,0.03f,0.0333333f,0.0366667f,0.04f,0.0433333f,0.0466667f,0.05f,0.0566667f,0.0633333f,0.07f,0.07f,0.07f,0.07f,0.0733333f,0.0766667f,0.08f,0.08f };
	//vector<float> Magnitudes = {0.111934553579764f,	0.106460935614618f,	0.100699704548526f,	0.0947001721104573f,	0.0890866491204974f,	0.0835569704783756f,	0.0775507540050590f,	0.0722382340567499f,	0.0670519961369095f,	0.0621838133597414f,	0.0565935658858452f,	0.0519303873398500f,	0.0473436952392266f,	0.0428843783633814f,	0.0389753239378729f,	0.0351914143864374f,	0.0315689677042525f,	0.0284535398945892f,	0.0255957249048243f,	0.0227266136854582f,	0.0203857703689526f,	0.0182702796747406f,	0.0162996829305633f,	0.0144787461518097f,	0.0129580533457382f,	0.0115033291355433f,	0.0102513560003608f,	0.00917063160436257f,	0.00820336236165088f,	0.00725137721071123f,	0.00648611579946720f };
	oMags.SetMagnitudes(Magnitudes);
	//oMags.SetIdentity();
	//oMags.SetZero();

	oIRGenerator.GenerateFilter( oMags, oIR2.GetData() );

	/*
	//Generate filter from magnitude response using yule-walker method
	ITADSP::CIIRCoefficients oYulewalkCoeffs( 4 );
	ITADSP::IIRFilterGenerator::Yulewalk( oIR, oYulewalkCoeffs );
	*/

	//Generate filter using the Burg method
	ITADSP::CIIRCoefficients oBurgCoeffs( filter_order, false );
	ITAStopWatch sw;
	sw.start();
	ITADSP::IIRFilterGenerator::Burg( oIR2, oBurgCoeffs );
	cout << timeToString( sw.stop() ) << endl << endl;


	CITAIIRFilterEngine oIIRFilterEngine(filter_order); //create an IIR filter
	oIIRFilterEngine.SetCoefficients(oBurgCoeffs); //set filter coefficients to those calculated with Burg

	ITASampleBuffer pfIn;
	pfIn.Load("WelcomeToVA.wav", fSampleRate);
	ITASampleBuffer pfOut(pfIn.GetLength());

	oIIRFilterEngine.Process(pfIn.GetData(), pfOut.GetData(), pfIn.GetLength()); //apply the filter to an input signal

	writeAudiofile("WelcomeToVA_filtered_burg_filter.wav", &pfOut, fSampleRate);

	//--------------------------------------------------------Output data------------------------------------------------------------------
	//Display output data in console
	cout << "Gain: " << oBurgCoeffs.vfNumerator[0] << endl << endl << "Denominators:" << endl;

	//writeAudiofile("Generated_IR_out_utd.wav", &oIR2, fSampleRate);

	for( int i=0; i<= oBurgCoeffs.uiOrder; i++ )
		cout << oBurgCoeffs.vfDenominator[i] << endl;

#ifdef WITH_JSON_SUPPORT //export generated coefficients as json file
	ITADSP::ExportIIRCoefficientsToJSON( "ITADSPIIRFilterGeneratorTest_burg_coeffs.json", oBurgCoeffs );
#endif

	return 255;
}
