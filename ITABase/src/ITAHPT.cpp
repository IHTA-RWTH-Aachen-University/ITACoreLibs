#include <ITAHPT.h>
#include <chrono>
#include <cinttypes>
#include <cmath>
#include <cstdio>
#include <limits>

namespace
{
constexpr double HPT_FREQUENCY = 1000000000.0;

ITATimerTicks nanosecondsToTicks( const std::chrono::nanoseconds& duration )
{
	return static_cast<ITATimerTicks>( duration.count( ) );
}
}

void ITAHPT_init( )
{
	// steady_clock is initialized by the C++ runtime. No explicit setup is required.
}

ITATimerTicks ITAHPT_now( )
{
	const auto duration = std::chrono::steady_clock::now( ).time_since_epoch( );
	return nanosecondsToTicks( std::chrono::duration_cast<std::chrono::nanoseconds>( duration ) );
}

double ITAHPT_frequency( )
{
	return HPT_FREQUENCY;
}

double ITAHPT_resolution( )
{
	return 1.0 / HPT_FREQUENCY;
}

ITATimerTicks toTimerTicks( double t )
{
	if( std::isnan( t ) )
		return 0;
	const double ticks = ceil( t * HPT_FREQUENCY );
	if( ticks >= static_cast<double>( std::numeric_limits<ITATimerTicks>::max( ) ) )
		return std::numeric_limits<ITATimerTicks>::max( );
	if( ticks <= static_cast<double>( std::numeric_limits<ITATimerTicks>::min( ) ) )
		return std::numeric_limits<ITATimerTicks>::min( );
	return static_cast<ITATimerTicks>( ticks );
}

double toSeconds( ITATimerTicks n )
{
	return static_cast<double>( n ) / HPT_FREQUENCY;
}

std::string toString( ITATimerTicks n )
{
	std::string sign;
	ITATimerTicks nsTotal = n;
	if( nsTotal < 0 )
	{
		sign = "-";
		if( nsTotal == std::numeric_limits<ITATimerTicks>::min( ) )
			nsTotal = std::numeric_limits<ITATimerTicks>::max( );
		else
			nsTotal = -nsTotal;
	}
	ITATimerTicks ns = nsTotal % 1000;
	ITATimerTicks mus = ( nsTotal / 1000 ) % 1000;
	ITATimerTicks ms = ( nsTotal / 1000000 ) % 1000;
	ITATimerTicks s = ( nsTotal / 1000000000 ) % 60;
	ITATimerTicks m = ( nsTotal / 60000000000LL ) % 60;
	ITATimerTicks h = nsTotal / 3600000000000LL;

	char buffer[255];
	std::snprintf( buffer, sizeof( buffer ), "%s%" PRId64 "h%" PRId64 "m%" PRId64 "s%" PRId64 "ms%" PRId64 "mks%" PRId64 "ns",
		sign.c_str( ),
		static_cast<std::int64_t>( h ), static_cast<std::int64_t>( m ), static_cast<std::int64_t>( s ),
		static_cast<std::int64_t>( ms ), static_cast<std::int64_t>( mus ), static_cast<std::int64_t>( ns ) );
	return std::string( buffer );
}

/*
std::string cleverFourDigits(double x) {
char buf[255];
if (x < 1)
sprintf(buf, "%0.3f", x);
else
if (x < 10)
sprintf(buf, "%0.2f", x);
else
if (x < 100)
sprintf(buf, "%0.1f", x);
else
sprintf(buf, "%0.0f", x);
return buf;
}
*/

std::string convertTimeToHumanReadableString( double dSeconds )
{
	char buf[255];

	// if (dSeconds == 0) return "0 s ";

	if( dSeconds < 0.000001 )
	{ // Kleiner als 1 ms
		// return cleverFourDigits(dSeconds*1000000000) + " ns";
		sprintf( buf, "%0.3f ns", dSeconds * 1000000000 );
		return std::string( buf );
	}

	if( dSeconds < 0.001 )
	{ // Kleiner als 1 ms
		// return cleverFourDigits(dSeconds*1000000) + " us";
		sprintf( buf, "%0.3f us", dSeconds * 1000000 );
		return std::string( buf );
	}

	if( dSeconds < 1 )
	{ // Kleiner als 1 ms
		// return cleverFourDigits(dSeconds*1000) + " ms";
		sprintf( buf, "%0.3f ms", dSeconds * 1000 );
		return std::string( buf );
	}
	/*
	    __int64 iSecs = ceil(dSeconds);
	    double iHSecs = dSeconds - iSecs;

	    if (iSecs < 60) {
	    sprintf(buf, "%0.3f s ", dSeconds);
	    return buf;
	    }
	    */
	sprintf( buf, "%0.3f s", dSeconds );
	return std::string( buf );
}