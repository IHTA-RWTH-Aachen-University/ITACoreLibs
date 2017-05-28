#include <ITAThirdOctaveFilterBank.h>
#include <ITABiquad.h>

#include <ITAAudiofileWriter.h>
#include <ITAStringUtils.h>
#include <ITAStopWatch.h>
#include <ITASampleBuffer.h>

#include <iostream>

using namespace std;

const double dSamplerate = 44100;
const int iFilterLength = 512;

//void testBiquadCascade() {
//	const float PARAMS[2][6] = { {1, 1, 1, 1, 1, 1}, {2, 2, 2, 2, 2, 2} };
//	CITABiquadCascade c(2, PARAMS);
//
//}

/*
void testSOSFilter() {
const CITABiquadParams p[] = { CITABiquadParams(0.000412886359F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.999701032925F, 0.999716977654F),
CITABiquadParams(0.000412886359F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.999762381947F, 0.999772667553F),
CITABiquadParams(0.000412886359F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.999701032925F, 0.999716977654F),
CITABiquadParams(0.000412886359F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.999762381947F, 0.999772667553F)};
const float PARAMS[4][6] = { {0.000412886359F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.999701032925F, 0.999716977654F},
{0.000412886359F, 1.000000000000F, 0.000000000000F, -1.000000000000F, -1.999762381947F, 0.999772667553F} };
//CITABiquadParams q();

CITASOSFilter filter(4, p);
CITABiquad b1(PARAMS[0]);
CITABiquad b2(PARAMS[1]);
CITABiquad b3(PARAMS[0]);
CITABiquad b4(PARAMS[1]);

const int CYCLES = 1000;

const int n=512;
float x[n];
// Dirac
for (int i=0; i<n; i++) x[i] = 0;
x[0]=1;

float y[n];
float tmp[n];

ITAStopwatch sw;
for (int k=0; k<CYCLES; k++) {
sw.start();
b1.Filter(x, tmp, n);
b2.Filter(tmp, tmp, n);
b3.Filter(tmp, tmp, n);
b4.Filter(tmp, y, n);
sw.stop();
}
printf("Runtime: %s\n", timeToString(sw.mean()).c_str());

sw.reset();
for (int k=0; k<CYCLES; k++) {
sw.start();
filter.Filter(x, y, n);
sw.stop();
}

printf("Runtime: %s\n", timeToString(sw.mean()).c_str());
// Normalize
float peak=0;
for (int i=0; i<n; i++) peak = std::max(peak, fabs(y[i]));
for (int i=0; i<n; i++) y[i] /= peak;

writeAudiofile("h.wav", y, n, 44100, ITA_INT24);
}
*/

void testBiquad()
{
	CITABiquad filter;
	filter.oParams.g = 0.0032693793622147F;

	// 10tes Terzband
	filter.oParams.b0 = 1;
	filter.oParams.b1 = 0;
	filter.oParams.b2 = -1;
	filter.oParams.a1 = -1.9940F;
	filter.oParams.a2 = 0.9950F;

	const int n = 16384;
	float x[ n ];
	// Dirac
	for( int i = 0; i < n; i++ ) x[ i ] = 0;
	x[ 0 ] = 1;

	ITASampleBuffer y( n );

	//const int CYCLES = 10000;

	ITAStopWatch sw;

	sw.reset();
	//for (int k=0; k<CYCLES; k++) {
	sw.start();
	//filter.Filter(x, y, n, 1, CITABiquad::OUTPUT_OVERWRITE);
	filter.Process( x, y.GetData(), n, 0.0, 1, CITABiquad::OUTPUT_OVERWRITE );
	//filter.Filter(x, y, n);
	//filter.Filter1(x[0], y[0]);
	sw.stop();
	//}
	printf( "Runtime: %s total, %s per sample\n",
		timeToString( sw.mean() ).c_str(),
		timeToString( sw.mean() / n ).c_str() );

	// Normalize
	float peak = 0;
	for( int i = 0; i < n; i++ ) peak = (std::max)( peak, fabs( y[ i ] ) );
	for( int i = 0; i < n; i++ ) y[ i ] /= peak;

	writeAudiofile( "h.wav", &y, 44100.0f, ITAQuantization::ITA_INT24 );
}

void testThirdOctaveFilterbank() {
	//const int n=(1<<17);
	const int n = 128;
	float* x = new float[ n ];
	// Dirac
	for( int i = 0; i < n; i++ ) x[ i ] = 0;
	x[ 0 ] = 1;

	ITASampleBuffer y( n );

	//ThirdOctaveFilterbank bank;
	CITAThirdOctaveFilterbank* bank = CITAThirdOctaveFilterbank::Create( dSamplerate, 128, CITAThirdOctaveFilterbank::IIR_BIQUADS_ORDER10 );
	std::vector< float > gains = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	//bank.SetGain(10, 0.01);
	//bank.SetGain(11, 0.001);
	//bank.SetGain(12, 0.050);
	//bank.SetGain(13, 0.30);
	//bank.SetGain(14, 0.80);
	//bank.SetGain(3, 2);
	CITAThirdOctaveMagnitudeSpectrum oGains;
	oGains.SetMagnitudes( gains );
	bank->SetGains( oGains, false );

	const int CYCLES = 100;

	ITAStopWatch sw;
	std::vector<double> dTimes( CYCLES );
	sw.reset();
	for( int k = 0; k < CYCLES; k++ ) {
		sw.start();
		bank->Process( x, y.GetData() );
		dTimes[ k ] = sw.stop();
	}

	printf( "Runtime: %s\n", timeToString( sw.mean() ).c_str() );

	// Normalize
	float peak = 0;
	for( int i = 0; i < n; i++ ) peak = std::max( peak, fabs( y[ i ] ) );
	for( int i = 0; i < n; i++ ) y[ i ] /= peak;

	writeAudiofile( "bankout.wav", &y, dSamplerate, ITAQuantization::ITA_INT24 );

	delete[] x;
	delete bank;
}

void benchmarkThirdOctaveFilterbank() {

	const int N = 44100 * 30;
	const int B = 512;
	int nBlocks = N / B;

	float* x = new float[ B ];

	// Dirac
	for( int i = 0; i < B; i++ ) x[ i ] = 0;
	x[ 0 ] = 1;

	float* y = new float[ B ];

	CITAThirdOctaveFilterbank* bank = CITAThirdOctaveFilterbank::Create( dSamplerate, B, CITAThirdOctaveFilterbank::FIR_SPLINE_LINEAR_PHASE );
	//CITAThirdOctaveFilterbank* bank = CITAThirdOctaveFilterbank::Create( dSamplerate, B, CITAThirdOctaveFilterbank::IIR_BIQUADS_ORDER10 );

	ITAStopWatch sw;
	std::vector<double> dTimes( nBlocks );

	sw.reset();
	for( int k = 0; k < nBlocks; k++ )
	{
		sw.start();
		bank->Process( x, y );
		dTimes[ k ] = sw.stop() * 1000000;
	}

	printf( "Runtime: min=%s, avg=%s, max=%s, std=%s\n",
		timeToString( sw.minimum() ).c_str(),
		timeToString( sw.mean() ).c_str(),
		timeToString( sw.maximum() ).c_str(),
		timeToString( sw.std_deviation() ).c_str() );

	printf( "Times [us]:\n\n%s", DoubleVecToString( dTimes, 3, "\n" ).c_str() );

	delete[] x;
	delete[] y;
}

void main()
{
	//testBiquad();
	//testSOSFilter();
	testThirdOctaveFilterbank();
	//benchmarkThirdOctaveFilterbank();
}
