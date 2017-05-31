#include <ITAThirdOctaveFilterBank.h>

#include <ITAAudiofileWriter.h>
#include <ITAStopWatch.h>
#include <ITASampleBuffer.h>

#include <iostream>

using namespace std;

const double g_dSampleRate = 44100;
const int g_iFilterLength = 512;

void TestThirdOctaveFilterbankIIR();
void TestThirdOctaveFilterbankFIR() {};

void main( int, char** )
{
	TestThirdOctaveFilterbankIIR();
	TestThirdOctaveFilterbankFIR();
}

void TestThirdOctaveFilterbankIIR()
{
	const int iSampleLength = ( 1 << 17 );
	CITAThirdOctaveFilterbank* pIIRFilterbank = CITAThirdOctaveFilterbank::Create( g_dSampleRate, iSampleLength, CITAThirdOctaveFilterbank::IIR_BIQUADS_ORDER10 );

	ITASampleBuffer x( iSampleLength );
	x[ 0 ] = 1.0f;

	CITAThirdOctaveMagnitudeSpectrum oMags;
	oMags.SetIdentity();

	pIIRFilterbank->SetGains( oMags );

	ITASampleBuffer y( iSampleLength );

	ITAStopWatch sw;
	sw.start();
	pIIRFilterbank->Process( x.GetData(), y.GetData() );
	sw.stop();
	cout << "Runtime identity magnitudes:" << sw.ToString() << endl;

	y.Normalize();
	writeAudiofile( "bankout_zeros_iir.wav", &y, g_dSampleRate );
	y.Zero();

	delete pIIRFilterbank;
	pIIRFilterbank = CITAThirdOctaveFilterbank::Create( g_dSampleRate, iSampleLength, CITAThirdOctaveFilterbank::IIR_BIQUADS_ORDER10 );
	
	oMags.SetZero();
	pIIRFilterbank->SetGains( oMags );
	
	sw.start();
	pIIRFilterbank->Process( x.GetData(), y.GetData() );
	sw.stop();
	cout << "Runtime zero magnitude:" << sw.ToString() << endl;

	y.Normalize();
	writeAudiofile( "bankout_identity_iir.wav", &y, g_dSampleRate );

	delete pIIRFilterbank;
	pIIRFilterbank = CITAThirdOctaveFilterbank::Create( g_dSampleRate, iSampleLength, CITAThirdOctaveFilterbank::IIR_BIQUADS_ORDER10 );

	oMags[ 10 ] = 0.01f;
	oMags[ 11 ] = 0.001f;
	oMags[ 12 ] = 0.050f;
	oMags[ 13 ] = 0.30f;
	oMags[ 14 ] = 0.80f;
	oMags[ 3 ] = 2.0f;

	pIIRFilterbank->SetGains( oMags );

	sw.start();
	pIIRFilterbank->Process( x.GetData(), y.GetData() );
	sw.stop();
	cout << "Runtime real magnitudes:" << sw.ToString() << endl;

	y.Normalize();
	writeAudiofile( "bankout_realmags_iir.wav", &y, g_dSampleRate );

	delete pIIRFilterbank;
}
