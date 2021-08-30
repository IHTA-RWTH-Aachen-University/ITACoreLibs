#include <ITAProfiler/profiler.h>
#include <fstream>
#include <iostream>
#include <sstream>

int main ( int nArgsIn, char** pccArgs )
{
	ITA_PROFILER_NAME_THREAD_MAIN ( );

	ITA_PROFILER_FUNCTION ( );

	ITA_PROFILER_SECTION ( "Loop" );

	for ( auto i = 0; i < 10; i++ )
	{
		ITA_PROFILER_EVENT_COUNT ( "event" )
		ITA_PROFILER_VALUE ( "i", i )
	}

	ITA_PROFILER_END_SECTION ( );

	try
	{
		std::ofstream myfile;
		myfile.open ( "example.json" );
		myfile << ITAProfiler::ProfilerToJson ( ).str ( );
		myfile.close ( );
	}
	catch ( const std::exception& e )
	{
		std::cout << e.what ( );
	}

	return 0;
}
