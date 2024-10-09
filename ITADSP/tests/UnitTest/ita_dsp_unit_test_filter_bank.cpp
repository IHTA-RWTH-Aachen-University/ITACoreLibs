#include "test_utils.h"

#include <ITAFFT.h>
#include <ITAThirdOctaveFilterbank.h>
#include <chrono>
#include <complex>
#include <thread>
#include <valarray>

constexpr float EPSILON = 1e-6f;

const std::unordered_map<int, std::string> realization_map { { CITAThirdOctaveFilterbank::FIR_SPLINE_LINEAR_PHASE, "FIR_SPLINE_LINEAR_PHASE" },
	                                                         { CITAThirdOctaveFilterbank::IIR_BIQUADS_ORDER10, "IIR_BIQUADS_ORDER10" },
	                                                         { CITAThirdOctaveFilterbank::IIR_BURG_ORDER4, "IIR_BURG_ORDER4" },
	                                                         { CITAThirdOctaveFilterbank::IIR_BURG_ORDER10, "IIR_BURG_ORDER10" } };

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

		std::vector<float> output_dft( 2 * num_samples, 0 );
		ITAFFT fft( ITAFFT::FFT_R2C, num_samples, output_dft.data( ), output_dft.data( ) );

		std::copy( output_samples.begin( ), output_samples.end( ), std::next( output_dft.begin( ), 0 ) );

		fft.execute( output_dft.data( ), output_dft.data( ) );

		output_dft.erase( std::next( output_dft.begin( ), num_samples + 3 ), output_dft.end( ) );

		std::valarray<float> output_dft_mags( num_samples / 2 + 1 );
		for( int i = 0; i < output_dft_mags.size( ); i++ )
		{
			output_dft_mags[i] = std::abs( std::complex<float>( output_dft[2 * i], output_dft[2 * i + 1] ) );
		}

		std::valarray<float> output_dft_mags_sliced = output_dft_mags[std::slice( 8, 383, 1 )];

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