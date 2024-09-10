#include "ITAFadingFunctions.hpp"
#include "test_utils.h"

using namespace ITA::DSP::FadingFunction;


TEST_CASE( "ITADSP::FadingFunctions", "[ITADSP][FadingFunctions]" )
{
	auto function = GENERATE( FadingFunction::LINEAR, FadingFunction::COSINE, FadingFunction::COSINE_SQUARE, FadingFunction::QUADRATIC, FadingFunction::CUBIC,
	                          FadingFunction::SQUARE_ROOT, FadingFunction::EXPONENTIAL, FadingFunction::LOGARITHMIC );

	DYNAMIC_SECTION( "Fading function: " << static_cast<int>( function ) )
	{
		auto direction = GENERATE( FadingDirection::FADE_IN, FadingDirection::FADE_OUT );

		DYNAMIC_SECTION( "Direction: " << static_cast<int>( direction ) )
		{
			SECTION( "Correct start and end" )
			{
				const auto desired_start_value = direction == FadingDirection::FADE_IN ? 0.0f : 1.0f;
				const auto desired_end_value   = direction == FadingDirection::FADE_IN ? 1.0f : 0.0f;

				const auto actual_start_value = fading_func( 0.f, direction, function );
				const auto actual_end_value   = fading_func( 1.f, direction, function );

				REQUIRE_THAT( actual_start_value, Catch::Matchers::WithinRel( desired_start_value, 1e-6f ) );
				REQUIRE_THAT( actual_end_value, Catch::Matchers::WithinRel( desired_end_value, 1e-6f ) );
			}

			SECTION( "All values are between 0 and 1" )
			{
				const auto n_Samples = 100;

				float prev_value = 0.f;
				if( direction == FadingDirection::FADE_OUT )
				{
					prev_value = 1.f;
				}
				for( auto i = 0; i <= n_Samples; ++i )
				{
					const auto fading_value = static_cast<float>( i ) / static_cast<float>( n_Samples );

					const auto actual_value = fading_func( fading_value, direction, function );

					REQUIRE( actual_value <= 1.f );
					REQUIRE( actual_value >= 0.f );

					if( direction == FadingDirection::FADE_IN )
					{
						REQUIRE( actual_value >= prev_value );
					}
					else
					{
						REQUIRE( actual_value <= prev_value );
					}
					prev_value = actual_value;
				}
			}
		}
	}
}