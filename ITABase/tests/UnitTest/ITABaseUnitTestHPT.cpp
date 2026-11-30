#include "ITABaseTestUtils.h"

#include <ITAHPT.h>

#include <chrono>
#include <thread>

TEST_CASE( "High-performance timer", "[ITABase][HPT]" )
{
	SECTION( "Uses nanosecond tick conversion" )
	{
		ITAHPT_init( );

		REQUIRE( ITAHPT_frequency( ) == 1000000000.0 );
		REQUIRE( ITAHPT_resolution( ) == 1e-9 );
		REQUIRE( toTimerTicks( 1.25 ) == 1250000000 );
		REQUIRE( toSeconds( 1250000000 ) == 1.25 );
		REQUIRE( toString( 3661002003004LL ) == "1h1m1s2ms3mks4ns" );
	}

	SECTION( "Returns monotonic timestamps" )
	{
		const ITATimerTicks first = ITAHPT_now( );
		std::this_thread::sleep_for( std::chrono::milliseconds( 2 ) );
		const ITATimerTicks second = ITAHPT_now( );

		REQUIRE( second > first );
	}
}
