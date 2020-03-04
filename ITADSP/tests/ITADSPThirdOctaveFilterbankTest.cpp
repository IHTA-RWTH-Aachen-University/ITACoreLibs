#include <ITAThirdOctaveFilterbank.h>

#include <ITAAudiofileWriter.h>
#include <ITAStopWatch.h>
#include <ITASampleBuffer.h>

#include <iostream>

using namespace std;

const double g_dSampleRate = 44100;
const int g_iFilterLength = 512;

void TestThirdOctaveFilterbankIIRBiquad();
void TestThirdOctaveFilterbankIIRBurg();
void TestThirdOctaveFilterbankFIR();

int main( int, char** )
{
	TestThirdOctaveFilterbankIIRBiquad();
	TestThirdOctaveFilterbankIIRBurg();
	TestThirdOctaveFilterbankFIR();
	return 255;
}

void TestThirdOctaveFilterbankIIRBiquad()
{
	const int iSampleLength = ( 1 << 17 );
	CITAThirdOctaveFilterbank* pIIRFilterbank = CITAThirdOctaveFilterbank::Create( g_dSampleRate, iSampleLength, CITAThirdOctaveFilterbank::IIR_BIQUADS_ORDER10 );

	ITASampleBuffer x( iSampleLength, true );
	x[ 0 ] = 1.0f;

	ITABase::CThirdOctaveGainMagnitudeSpectrum oMags;
	oMags.SetIdentity();

	pIIRFilterbank->SetMagnitudes( oMags, false );

	ITASampleBuffer y( iSampleLength );

	ITAStopWatch sw;
	sw.start();
	pIIRFilterbank->Process( x.GetData(), y.GetData() );
	sw.stop();
	cout << "Runtime identity magnitudes: " << sw.ToString() << endl;

	y.Normalize();
	writeAudiofile( "ITADSPThirdOctaveFilterbankTest_IIRBiquad_Identity.wav", &y, g_dSampleRate );
	y.Zero();

	pIIRFilterbank->Clear();

	oMags.SetZero();
	pIIRFilterbank->SetMagnitudes( oMags, false );

	sw.start();
	pIIRFilterbank->Process( x.GetData(), y.GetData() );
	sw.stop();
	cout << "Runtime zero magnitude: " << sw.ToString() << endl;

	y.Normalize();
	writeAudiofile( "ITADSPThirdOctaveFilterbankTest_IIRBiquad_Zeros.wav", &y, g_dSampleRate );

	pIIRFilterbank->Clear();

	// dB values
	oMags[ 3 ] = 3.0f;
	oMags[ 10 ] = -3.0f;
	oMags[ 11 ] = -6.0f;
	oMags[ 12 ] = -9.0f;
	oMags[ 13 ] = -9.0f;
	oMags[ 14 ] = -7.0f;

	pIIRFilterbank->SetMagnitudes( oMags );

	sw.start();
	pIIRFilterbank->Process( x.GetData(), y.GetData() );
	sw.stop();
	cout << "Runtime real magnitudes: " << sw.ToString() << endl;

	y.Normalize();
	writeAudiofile( "ITADSPThirdOctaveFilterbankTest_IIRBiquad_SomeBands.wav", &y, g_dSampleRate );

	delete pIIRFilterbank;
}

void TestThirdOctaveFilterbankIIRBurg()
{
	const int iSampleLength = ( 1 << 17 );
	CITAThirdOctaveFilterbank* pIIRFilterbank = CITAThirdOctaveFilterbank::Create( g_dSampleRate, iSampleLength, CITAThirdOctaveFilterbank::IIR_BURG_ORDER4 );

	ITASampleBuffer x( iSampleLength, true );
	x[ 0 ] = 1.0f;

	ITABase::CThirdOctaveGainMagnitudeSpectrum oMags;

	oMags.SetIdentity();
	pIIRFilterbank->SetMagnitudes( oMags, false );

	ITASampleBuffer y( iSampleLength );

	ITAStopWatch sw;
	sw.start();
	pIIRFilterbank->Process( x.GetData(), y.GetData() );
	sw.stop();
	cout << "Runtime identity magnitudes: " << sw.ToString() << endl;
	cout << "RMS (energy): " << y.RootMeanSquare( false ) << endl;

	y.Normalize();
	writeAudiofile( "ITADSPThirdOctaveFilterbankTest_IIRBurg_Identity.wav", &y, g_dSampleRate );
	y.Zero();

	pIIRFilterbank->Clear();


	oMags.SetIdentity();
	oMags.Multiply( 0.5f );
	pIIRFilterbank->SetMagnitudes( oMags, false );

	sw.start();
	pIIRFilterbank->Process( x.GetData(), y.GetData() );
	sw.stop();
	cout << "Runtime identity half energy magnitudes: " << sw.ToString() << endl;
	cout << "RMS (energy): " << y.RootMeanSquare( false ) << endl;

	y.Normalize();
	writeAudiofile( "ITADSPThirdOctaveFilterbankTest_IIRBurg_IdentityHalfEnergy.wav", &y, g_dSampleRate );
	y.Zero();

	pIIRFilterbank->Clear();


	oMags.SetZero();
	pIIRFilterbank->SetMagnitudes( oMags, false );

	sw.start();
	pIIRFilterbank->Process( x.GetData(), y.GetData() );
	sw.stop();
	cout << "Runtime zero magnitude: " << sw.ToString() << endl;
	cout << "RMS (energy): " << y.RootMeanSquare( false ) << endl;

	y.Normalize();
	writeAudiofile( "ITADSPThirdOctaveFilterbankTest_IIRBurg_Zeros.wav", &y, g_dSampleRate );

	pIIRFilterbank->Clear();

	// dB values
	oMags[ 3 ] = 3.0f;
	oMags[ 10 ] = -3.0f;
	oMags[ 11 ] = -6.0f;
	oMags[ 12 ] = -9.0f;
	oMags[ 13 ] = -9.0f;
	oMags[ 14 ] = -7.0f;

	pIIRFilterbank->SetMagnitudes( oMags );

	sw.start();
	pIIRFilterbank->Process( x.GetData(), y.GetData() );
	sw.stop();
	cout << "Runtime real magnitudes: " << sw.ToString() << endl;
	cout << "RMS (energy): " << y.RootMeanSquare( false ) << endl;

	y.Normalize();
	writeAudiofile( "ITADSPThirdOctaveFilterbankTest_IIRBurg_SomeBands.wav", &y, g_dSampleRate );

	// High pass
	oMags.SetIdentity();
	for( int i = 15; i >= 0; i-- )
		oMags[ i ] = powf( 0.5f, 15 - i );

	pIIRFilterbank->SetMagnitudes( oMags );

	sw.start();
	pIIRFilterbank->Process( x.GetData(), y.GetData() );
	sw.stop();
	cout << "Runtime high pass magnitudes: " << sw.ToString() << endl;
	cout << "RMS (energy): " << y.RootMeanSquare( false ) << endl;

	y.Normalize();
	writeAudiofile( "ITADSPThirdOctaveFilterbankTest_IIRBurg_HighPass.wav", &y, g_dSampleRate );

	delete pIIRFilterbank;
}

void TestThirdOctaveFilterbankFIR()
{
	const int iSampleLength = ( 1 << 17 );
	CITAThirdOctaveFilterbank* pIIRFilterbank = CITAThirdOctaveFilterbank::Create( g_dSampleRate, iSampleLength, CITAThirdOctaveFilterbank::FIR_SPLINE_LINEAR_PHASE );

	ITASampleBuffer x( iSampleLength );
	x[ 0 ] = 1.0f;

	ITABase::CThirdOctaveGainMagnitudeSpectrum oMags;
	oMags.SetIdentity();

	pIIRFilterbank->SetMagnitudes( oMags, false );

	ITASampleBuffer y( iSampleLength );

	ITAStopWatch sw;
	sw.start();
	pIIRFilterbank->Process( x.GetData(), y.GetData() );
	sw.stop();
	cout << "Runtime identity magnitudes:" << sw.ToString() << endl;

	y.Normalize();
	writeAudiofile( "ITADSPThirdOctaveFilterbankTest_FIR_Identity.wav", &y, g_dSampleRate );
	y.Zero();

	pIIRFilterbank->Clear();

	oMags.SetZero();
	pIIRFilterbank->SetMagnitudes( oMags, false );

	sw.start();
	pIIRFilterbank->Process( x.GetData(), y.GetData() );
	sw.stop();
	cout << "Runtime zero magnitude:" << sw.ToString() << endl;

	y.Normalize();
	writeAudiofile( "ITADSPThirdOctaveFilterbankTest_FIR_Zeros.wav", &y, g_dSampleRate );

	pIIRFilterbank->Clear();

	// dB values
	oMags[ 3 ] = 3.0f;
	oMags[ 10 ] = -3.0f;
	oMags[ 11 ] = -6.0f;
	oMags[ 12 ] = -9.0f;
	oMags[ 13 ] = -9.0f;
	oMags[ 14 ] = -7.0f;

	pIIRFilterbank->SetMagnitudes( oMags );

	sw.start();
	pIIRFilterbank->Process( x.GetData(), y.GetData() );
	sw.stop();
	cout << "Runtime real magnitudes:" << sw.ToString() << endl;

	y.Normalize();
	writeAudiofile( "ITADSPThirdOctaveFilterbankTest_FIR_SomeBands.wav", &y, g_dSampleRate );

	delete pIIRFilterbank;
}
