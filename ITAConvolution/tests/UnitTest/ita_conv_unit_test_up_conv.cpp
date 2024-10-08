#include "test_utils.h"

#include <ITAUPConvolution.h>
#include <ITAUPFilter.h>

constexpr float EPSILON = 1e-6f;

TEST_CASE( "ITAConvolution::UPConvolution/General", "[ITAConvolution][UPConvolution][Required]" )
{
	const auto block_length       = GENERATE( 32, 64, 128, 256, 512 );
	const auto filter_taps        = GENERATE( 8, 16, 32, 64, 128, 1024 );
	const auto third_oct_settings = GENERATE( true, false );

	ITAUPConvolution convolver( block_length, filter_taps );

	if( third_oct_settings )
	{
		// Values taken from CITAThirdOctaveFilterbankFIR
		convolver.SetFilterExchangeFadingFunction( ITABase::FadingFunction::COSINE_SQUARE );
		convolver.SetFilterCrossfadeLength( 32 );
	}

	std::vector<float> input_samples = GENERATE_COPY( chunk( block_length, take( block_length, random( -1.f, 1.f ) ) ) );
	std::vector<float> output_samples;
	output_samples.resize( block_length );

	DYNAMIC_SECTION( "Settings: " << ( third_oct_settings ? "1/3 oct" : "default" ) )
	{
		SECTION( "Identity" )
		{
			std::vector<float> filter( filter_taps, 0 );
			filter[0] = 1;

			ITAUPFilter* pFilter = convolver.RequestFilter( );
			pFilter->Load( filter.data( ), filter_taps );

			convolver.ExchangeFilter( pFilter, ITABase::FadingFunction::SWITCH );
			pFilter->Release( ); // Auto-release

			convolver.Process( input_samples.data( ), output_samples.data( ) );

			test_vectors_equal( output_samples, input_samples, EPSILON );
		}

		SECTION( "Zero" )
		{
			std::vector<float> filter( filter_taps, 0 );

			ITAUPFilter* pFilter = convolver.RequestFilter( );
			pFilter->Load( filter.data( ), filter_taps );

			convolver.ExchangeFilter( pFilter, ITABase::FadingFunction::SWITCH );
			pFilter->Release( ); // Auto-release

			convolver.Process( input_samples.data( ), output_samples.data( ) );

			test_vectors_equal( output_samples, std::vector<float>( block_length, 0 ), EPSILON );
		}
	}
}