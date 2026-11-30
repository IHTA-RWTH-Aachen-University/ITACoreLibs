#include "../../src/ITAThirdOctaveFilterbankIIRCoefficients.h"
#include "test_utils.h"

#include <ITABiquad.h>
#include <chrono>
#include <thread>

constexpr float EPSILON = 1e-6f;

TEST_CASE( "ITADSP::Biquad/Bandpass", "[ITADSP][Biquad][Required]" )
{
	const int num_samples = 1024;

	std::array<CITABiquad, 5> biquads;
	for( int i = 0; i < 5; i++ )
	{
		biquads[i].oParams.SetParameters( FB_BIQUAD_PARAMS[21][i] );
	}

	std::vector<float> input_samples( num_samples, 0 );
	input_samples[0] = 1;
	std::vector<float> output_samples;
	output_samples.resize( num_samples );

	biquads[0].Process( input_samples.data( ), output_samples.data( ), num_samples );
	for( int i = 1; i < 5; i++ )
	{
		biquads[i].Process( output_samples.data( ), output_samples.data( ), num_samples );
	}

	// The result samples from the file were manually calculated via matlab by creating a biquad filter with the same coefficients
	const auto expected = read_result_file<float>( "Biquad_band_22_impulse.txt" );

	test_vectors_equal( output_samples, expected, EPSILON );
}