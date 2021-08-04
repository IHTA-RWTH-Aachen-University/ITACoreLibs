#ifndef INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_KEY
#define INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_KEY

// std includes
#include <thread>

namespace ITA
{
	namespace SimulationScheduler
	{
		namespace Profiler
		{
			///
			/// \brief Key for the Profiler maps.
			///
			struct ProfilerKey
			{
				std::string sName;
				std::string sFunction;
				std::string sFile;
				std::thread::id iThreadId;

				bool operator==( const ProfilerKey& other ) const
				{
					return ( sName == other.sName
							 && sFunction == other.sFunction
							 && sFile == other.sFile
							 && iThreadId == other.iThreadId );
				}
			};
		} // namespace Profiler
	} // namespace SimulationScheduler
} // namespace ITA

namespace std
{
	template <>
	struct hash<ITA::SimulationScheduler::Profiler::ProfilerKey>
	{
		std::size_t operator()( const ITA::SimulationScheduler::Profiler::ProfilerKey& k ) const
		{
			using std::size_t;
			using std::hash;
			using std::string;

			return ( ( ( hash<string> ( )( k.sName ) ^ ( hash<string> ( )( k.sFunction ) << 1 ) ) >> 1 ) ^ ( hash<string> ( )( k.sFile ) << 1 ) >> 1 ) ^ ( hash<std::thread::id> ( )( k.iThreadId ) << 1 );
		}
	};
} // namespace std

#endif // INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_KEY