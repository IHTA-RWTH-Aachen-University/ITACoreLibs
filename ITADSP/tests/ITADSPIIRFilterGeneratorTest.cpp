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
#include <ccomplex>
#include <memory>

using namespace std;

const float g_fSampleRate = 44100;

int main( int, char** )
{
	complex< float > cfVal;
	auto cfVal2 = std::conj(cfVal);
	ITABase::CFiniteImpulseResponse oIR;
	float fSampleRate;
	//oIR.Load( "ITADSPIIRFilterGeneratorTest_IR_in.wav", fSampleRate );
	oIR.Load("ITADSPIIRFilterTest_out.wav", fSampleRate);

	auto p2 = std::make_shared<ITABase::CFiniteImpulseResponse>();
	auto p3 = p2;

	ITABase::CFiniteImpulseResponse oIR2( 1024, g_fSampleRate );
	CITAThirdOctaveFIRFilterGenerator oIRGenerator( oIR2.GetSampleRate(), oIR2.GetLength() );

	ITABase::CThirdOctaveGainMagnitudeSpectrum oMags;
	oMags.SetIdentity();
	oIRGenerator.GenerateFilter( oMags, oIR2.GetData() );

	//ITADSP::CIIRCoefficients oYulewalkCoeffs( 4 );
	//ITADSP::IIRFilterGenerator::Yulewalk( oIR, oYulewalkCoeffs );
	ITADSP::CIIRCoefficients oBurgCoeffs( 4, false );
	ITAStopWatch sw;
	sw.start();
	ITADSP::IIRFilterGenerator::Burg( oIR, oBurgCoeffs );
	cout << timeToString( sw.stop() ) << endl;
	
	for( int i=0; i<= oBurgCoeffs.uiOrder; i++ )
		cout << oBurgCoeffs.vfDenominator[i] << endl;

#ifdef WITH_JSON_SUPPORT
	ITADSP::ExportIIRCoefficientsToJSON( "ITADSPIIRFilterGeneratorTest_burg_coeffs.json", oBurgCoeffs );
#endif

	return 255;
}
