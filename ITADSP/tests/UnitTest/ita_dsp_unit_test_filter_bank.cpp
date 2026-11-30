#include "test_utils.h"

#include <ITAFFT.h>
#include <ITAThirdOctaveFilterbank.h>
#include <ITAThirdOctaveMagnitudeSpectrum.h>
#include <ITAMagnitudeSpectrum.h>
#include <chrono>
#include <complex>
#include <thread>
#include <valarray>

constexpr float EPSILON = 1e-6f;
constexpr float EPSILON_DB = 1.0f;

const std::unordered_map<int, std::string> realization_map { { CITAThirdOctaveFilterbank::FIR_SPLINE_LINEAR_PHASE, "FIR_SPLINE_LINEAR_PHASE" },
	                                                         { CITAThirdOctaveFilterbank::IIR_BIQUADS_ORDER10, "IIR_BIQUADS_ORDER10" },
	                                                         { CITAThirdOctaveFilterbank::IIR_BURG_ORDER4, "IIR_BURG_ORDER4" },
	                                                         { CITAThirdOctaveFilterbank::IIR_BURG_ORDER10, "IIR_BURG_ORDER10" } };

/// Searches for nerest value in vector and returns respective index
template<typename T>
long int nearest_neighbor( const std::vector<T>& vector, const T value )
{
	auto it = std::lower_bound( vector.begin( ), vector.end( ), value );
	long int idx_nearest;
	if( it == vector.begin( ) )
		idx_nearest = 0;
	else if( it == vector.end( ) )
		idx_nearest = vector.size( ) - 1;
	else
	{
		auto dist_lower = std::abs( *( it - 1 ) - value );
		auto dist_upper = std::abs( *it - value );
		if( dist_lower < dist_upper )
			idx_nearest = std::distance( vector.begin( ), it - 1 );
		else
			idx_nearest = std::distance( vector.begin( ), it );
	}
	return idx_nearest;
}

template<typename T>
std::vector<T> time_signal_to_magnitude_bins( const std::vector<T>& time_signal )
{
	const int num_samples = (int)time_signal.size( );
	std::vector<T> output_dft( 2 * num_samples, 0 );
	ITAFFT fft( ITAFFT::FFT_R2C, num_samples, output_dft.data( ), output_dft.data( ) );

	std::copy( time_signal.begin( ), time_signal.end( ), std::next( output_dft.begin( ), 0 ) );

	fft.execute( output_dft.data( ), output_dft.data( ) );

	output_dft.erase( std::next( output_dft.begin( ), num_samples + 3 ), output_dft.end( ) );

	std::vector<T> output_dft_mags( num_samples / 2 + 1 );
	for( int i = 0; i < output_dft_mags.size( ); i++ )
	{
		output_dft_mags[i] = std::abs( std::complex<T>( output_dft[2 * i], output_dft[2 * i + 1] ) );
	}
	return output_dft_mags;
}
ITABase::CGainMagnitudeSpectrum time_signal_to_magnitude_spectrum( const std::vector<float>& time_signal, const float sampling_rate = 44100.0f )
{
	auto dft_mags = time_signal_to_magnitude_bins( time_signal );

	const int num_samples = (int)time_signal.size( );
	const int num_bins    = (int)dft_mags.size( );

	const float delta_freq = sampling_rate / (float)num_samples;
	std::vector<float> frequency_bins( num_bins );
	for( int i = 0; i < num_bins; i++ )
		frequency_bins[i] = i * delta_freq;

	auto magnitude_spectrum = ITABase::CGainMagnitudeSpectrum( num_bins );
	magnitude_spectrum.SetCenterFrequencies( frequency_bins );
	magnitude_spectrum.SetMagnitudes( dft_mags );
	return magnitude_spectrum;
}
ITABase::CThirdOctaveGainMagnitudeSpectrum time_signal_to_third_octave_magnitude_spectrum( const std::vector<float>& time_signal, const float sampling_rate = 44100.0f )
{
	ITABase::CThirdOctaveGainMagnitudeSpectrum third_octave_spectrum;

	auto magnitude_spectrum = time_signal_to_magnitude_spectrum( time_signal );
	auto frequency_bins    = magnitude_spectrum.GetCenterFrequencies( );

	for( int i = 0; i < third_octave_spectrum.GetNumBands( ); i++ )
	{
		const auto freq    = third_octave_spectrum.GetCenterFrequencies( )[i];
		const auto idx_nearest_freq = nearest_neighbor( frequency_bins, freq );
		third_octave_spectrum.SetMagnitude( i, magnitude_spectrum[idx_nearest_freq] );
	}
	return third_octave_spectrum;
}

TEST_CASE( "ITADSP::ThirdOctaveFilterbank::Base", "[ITADSP][ThirdOctaveFilterbank][Required]" )
{
	constexpr int num_samples = 1024;

	auto realization = GENERATE( CITAThirdOctaveFilterbank::IIR_BURG_ORDER4, CITAThirdOctaveFilterbank::IIR_BURG_ORDER10 );

	DYNAMIC_SECTION( "Realization: " << realization_map.at( realization ) )
	{
		auto filterbank = CITAThirdOctaveFilterbank::CreateUnique( 44100.0, num_samples, realization );

		REQUIRE( filterbank != nullptr );

		std::vector<float> input_samples = GENERATE_COPY( chunk( num_samples, take( num_samples, random( -1.f, 1.f ) ) ) );
		std::vector<float> output_samples;
		output_samples.resize( num_samples );

		SECTION( "Identity" )
		{
			filterbank->SetIdentity( false );
			filterbank->Process( input_samples.data( ), output_samples.data( ) );

			test_vectors_equal( output_samples, input_samples, EPSILON );
		}
	}
}

TEST_CASE( "ITADSP::ThirdOctaveFilterbank::IIR", "[ITADSP][ThirdOctaveFilterbank][Required][IIR]" )
{
	constexpr int num_samples = 1024;

	auto realization = GENERATE( CITAThirdOctaveFilterbank::FIR_SPLINE_LINEAR_PHASE, CITAThirdOctaveFilterbank::IIR_BIQUADS_ORDER10 );

	auto filterbank = CITAThirdOctaveFilterbank::CreateUnique( 44100.0, num_samples, realization );

	REQUIRE( filterbank != nullptr );

	std::vector<float> input_samples( num_samples, 0 );
	input_samples[0] = 1;
	std::vector<float> output_samples;
	output_samples.resize( num_samples );

	SECTION( "Identity" )
	{
		filterbank->SetIdentity( false );
		filterbank->Process( input_samples.data( ), output_samples.data( ) );

		auto output_dft_mags = time_signal_to_magnitude_bins( output_samples );

		std::vector<float> output_dft_mags_sliced = { output_dft_mags.begin( ) + 8, output_dft_mags.begin( ) + 383 };

		float allowed_delta = EPSILON;
		if( realization == CITAThirdOctaveFilterbank::IIR_BIQUADS_ORDER10 )
		{
			// TODO: this delta has to come down.
			allowed_delta = 0.3f;
		}

		for( int i = 0; i < output_dft_mags_sliced.size( ); i++ )
		{
			CHECK( output_dft_mags_sliced[i] >= 1.0f - allowed_delta );
			CHECK( output_dft_mags_sliced[i] <= 1.0f + allowed_delta );
		}
	}
}

ITABase::CThirdOctaveGainMagnitudeSpectrum lin_db_increase_spectrum( )
{
	auto target_spectrum = ITABase::CThirdOctaveGainMagnitudeSpectrum( );
	for( int i = 0; i < target_spectrum.GetNumBands( ); i++ )
	{
		const float target_db = 2.0f * ( i + 1 );
		target_spectrum[i]    = db_to_gain( target_db );
	}
	return target_spectrum;
}
ITABase::CThirdOctaveGainMagnitudeSpectrum simple_low_pass_spectrum( )
{
	auto target_spectrum = ITABase::CThirdOctaveGainMagnitudeSpectrum( );
	for( int i = 0; i < target_spectrum.GetNumBands( ); i++ )
	{
		float target_db;
		if( i <= 10 )
			target_db = 0.0f;
		else if( i <= 16 )
			target_db = -1.0f * ( i - 10 );
		else
			target_db = -2.0f * ( i - 16 ) - 6.0f;

		target_spectrum[i] = db_to_gain( target_db );
	}
	return target_spectrum;
}

TEST_CASE( "ITADSP::ThirdOctaveFilterbank::DiracInput", "[ITADSP][ThirdOctaveFilterbank][Required][IIR][FIR]" )
{
	constexpr int num_samples = 1024 * 16; // Leads to a frequency resolution of approx. 2.2 Hz
	constexpr float sampling_rate = 44100.0;

	std::vector<float> dirac_signal( num_samples, 0.0f );
	dirac_signal[0] = 1.0f;
	std::vector<float> output_samples( num_samples );

	auto realization = GENERATE( CITAThirdOctaveFilterbank::IIR_BIQUADS_ORDER10, CITAThirdOctaveFilterbank::FIR_SPLINE_LINEAR_PHASE );
	auto target_spectrum = GENERATE( simple_low_pass_spectrum( ), lin_db_increase_spectrum( ) );
	DYNAMIC_SECTION( "Realization: " << realization_map.at( realization ) )
	{
		auto filterbank = CITAThirdOctaveFilterbank::CreateUnique( (double)sampling_rate, num_samples, realization );
		REQUIRE( filterbank != nullptr );
		filterbank->SetMagnitudes( target_spectrum, false );
		filterbank->Process( dirac_signal.data( ), output_samples.data( ) );
		auto output_spectrum = time_signal_to_third_octave_magnitude_spectrum( output_samples, sampling_rate );

		// Do not test first and last frequency bin, since IIR does not really touch those
		std::vector<float> actual   = { output_spectrum.GetMagnitudes( ).begin( ) + 1, output_spectrum.GetMagnitudes( ).end( ) - 1 };
		std::vector<float> expected = { target_spectrum.GetMagnitudes( ).begin( ) + 1, target_spectrum.GetMagnitudes( ).end( ) - 1 };
		test_gain_vector_equal_db( actual, expected, EPSILON_DB );
	}
}