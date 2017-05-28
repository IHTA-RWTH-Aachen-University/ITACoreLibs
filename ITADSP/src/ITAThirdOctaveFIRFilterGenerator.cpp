#include <ITAThirdOctaveFIRFilterGenerator.h>

#include <ITAConstants.h>
#include <ITAFastMath.h>
#include <ITANumericUtils.h>
#include <ITAStringUtils.h>
#include <ITAThirdOctaveMagnitudeSpectrum.h>

#include <spline.h>

// Debug:
#include <iomanip>
#include <iostream>
#include <fstream>

// Debugging flags
#define DUMP_INTERPOLATED_MAGNITUDES 0

CITAThirdOctaveFIRFilterGenerator::CITAThirdOctaveFIRFilterGenerator( const double dSampleRate, const int iFilterLength )
	: m_dSamplerate( dSampleRate )
	, m_iFilterLength( iFilterLength )
	, m_ypp( nullptr )
	, m_pfInputFreqs( nullptr )
	, m_pfInputData( nullptr )
	, m_pfBuf1( nullptr )
	, m_pfBuf2( nullptr )
	, m_bWindow( false )
{
	m_iInputFreqs = CITAThirdOctaveMagnitudeSpectrum::GetNumBands() + 2;
	m_pfInputFreqs = fm_falloc( m_iInputFreqs, true );
	m_pfInputFreqs[ 0 ] = 0;	// Left margin
	for( int i = 0; i < CITAThirdOctaveMagnitudeSpectrum::GetNumBands(); i++ )
		m_pfInputFreqs[ i + 1 ] = CITAThirdOctaveMagnitudeSpectrum::GetCenterFrequencies()[ i ];
	m_pfInputFreqs[ m_iInputFreqs - 1 ] = ( float ) dSampleRate / 2;	// Right margin: Nyquist frequency

	m_pfInputData = fm_falloc( m_iInputFreqs, true );

	// DFT frequency bandwidth
	m_fDeltaF = ( float ) dSampleRate / ( float ) iFilterLength;

	// Number of symetric DFT coefficients;
	m_iDFTCoeffs = iFilterLength / 2 + 1;

	m_pfBuf1 = fm_falloc( 2 * m_iDFTCoeffs, false );
	m_pfBuf2 = fm_falloc( iFilterLength, false );
	m_pfWindow = fm_falloc( iFilterLength, false );

	// Windowing function (Hann window)
	float c = 2 * ITAConstants::PI_F / ( float ) ( m_iFilterLength - 1 );
	for( int i = 0; i < m_iFilterLength; i++ )
	{
		m_pfWindow[ i ] = 0.5F * ( 1 - cos( c*i ) );
	}

	m_ifft.plan( ITAFFT::IFFT_C2R, iFilterLength, m_pfBuf1, m_pfBuf2 );

	m_sDumpFilename = "interpolated_magnitudes.csv";
}

CITAThirdOctaveFIRFilterGenerator::~CITAThirdOctaveFIRFilterGenerator()
{
	fm_free( m_pfInputFreqs );
	fm_free( m_pfInputData );
	fm_free( m_pfBuf1 );
	fm_free( m_pfBuf2 );
	fm_free( m_pfWindow );
}

int CITAThirdOctaveFIRFilterGenerator::GetFilterLength() const
{
	return m_iFilterLength;
}
int CITAThirdOctaveFIRFilterGenerator::GetLatency() const
{
	// Latency = Half DFT period (ceil)
	return uprdiv( m_iFilterLength, 2 );
}

double CITAThirdOctaveFIRFilterGenerator::GetAverageRuntime() const
{
	return m_sw.mean();
}

void CITAThirdOctaveFIRFilterGenerator::SetDumpFilename( const std::string& sFilename )
{
	m_sDumpFilename = sFilename;
}

void CITAThirdOctaveFIRFilterGenerator::GenerateFilter( const CITAThirdOctaveMagnitudeSpectrum& oTOMagnitudes, float* pfFilterCoeffs )
{
	m_sw.start();

	// [fwe] Intermediate bugfix. Wrong filter for identity
	const float EPSILON = 0.001F;
	bool bZero = true;
	bool bIdent = true;
	for( int i = 0; i<CITAThirdOctaveMagnitudeSpectrum::GetNumBands(); i++ )
	{
		bZero &= ( oTOMagnitudes[ i ] > -EPSILON ) && ( oTOMagnitudes[ i ] < EPSILON );
		bIdent &= ( oTOMagnitudes[ i ] > 1 - EPSILON ) && ( oTOMagnitudes[ i ] < 1 + EPSILON );
	}

	if( bZero )
	{
		for( int i = 0; i < m_iFilterLength; i++ )
			pfFilterCoeffs[ i ] = 0;
		return;
	}

	if( bIdent )
	{
		for( int i = 0; i < m_iFilterLength; i++ )
			pfFilterCoeffs[ i ] = 0;
		pfFilterCoeffs[ m_iFilterLength / 2 ] = 1;
		return;
	}

	// 1st step: Interpolate the magnitudes

	m_pfInputData[ 0 ] = 1;
	memcpy( &m_pfInputData[ 1 ], &oTOMagnitudes.GetMagnitudes(), CITAThirdOctaveMagnitudeSpectrum::GetNumBands() * sizeof( float ) );
	m_pfInputData[ m_iInputFreqs - 1 ] = 0;

	// Initialize cubic spline interpolation
	m_ypp = spline_cubic_set( m_iInputFreqs,
		m_pfInputFreqs,
		m_pfInputData,
		1, // Left boundary condition => 1st derivative m=0
		0,
		1, // Right boundary condition => 1st derivative m=0
		0 );
	float fDummy;
	float fScale = 1 / ( float ) m_iFilterLength;

	// No DC offset, ever!
	m_pfBuf1[ 0 ] = 0;
	m_pfBuf1[ 1 ] = 0;

#if (DUMP_INTERPOLATED_MAGNITUDES==1)
	std::ofstream coeffs_file;
	coeffs_file.open(m_sDumpFilename);
	coeffs_file << "# 1/3 magnitudes: " << FloatArrayToString(pfThirdOctaveMagnitudes, CITAThirdOctaveMagnitudes::nBands, 3) << std::endl;
	coeffs_file << "# Num DFT coeffs: " << m_iDFTCoeffs << std::endl;
	coeffs_file << "# DFT bin bandwidth: " << m_fDeltaF << " Hz" << std::endl << std::endl;
#endif

	for( int i = 1; i < m_iDFTCoeffs; i++ )
	{
		float x = spline_cubic_val( m_iInputFreqs,
			m_pfInputFreqs,
			i*m_fDeltaF,
			m_pfInputData,
			m_ypp,
			&fDummy,
			&fDummy );

#if (DUMP_INTERPOLATED_MAGNITUDES==1)
		//std::setprecision(12) << std::ios::fixed << 
		coeffs_file << (i*m_fDeltaF) << "\t" 
			<< x << std::endl;
#endif

		// Phase-shift by half the FFT-period: Negate all odd DFT coefficients
		m_pfBuf1[ 2 * i ] = ( ( i % 2 ) == 0 ) ? x*fScale : -x*fScale;
		m_pfBuf1[ 2 * i + 1 ] = 0;
	}

#if (DUMP_INTERPOLATED_MAGNITUDES==1)
	coeffs_file.close();
#endif

	// DEBUG:
	//std::cout << FloatArrayToString(m_pfBuf1, m_iDFTCoeffs*2, 3) << std::endl;

	// 2nd step: Convert into time-domain (out-of-place C2R-IFFT)
	m_ifft.execute();

	// 3rd (optional) step: Hann window in the time-domain (optional)
	if( m_bWindow )
	{
		for( int i = 0; i < m_iFilterLength; i++ )
			pfFilterCoeffs[ i ] = m_pfBuf2[ i ] * m_pfWindow[ i ];
	}
	else
	{
		for( int i = 0; i < m_iFilterLength; i++ )
			pfFilterCoeffs[ i ] = m_pfBuf2[ i ];
	}

	//writeAudiofile()
	// TODO: Minimum-phase?

	m_sw.stop();
}
