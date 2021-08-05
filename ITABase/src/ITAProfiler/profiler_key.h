#ifndef INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_KEY
#define INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_KEY

// std includes
#include <thread>

namespace ITAProfiler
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

		bool operator== ( const ProfilerKey& other ) const
		{
			return ( sName == other.sName && sFunction == other.sFunction && sFile == other.sFile && iThreadId == other.iThreadId );
		}
	};
} // namespace ITAProfiler

namespace std
{
	template<>
	struct hash<ITAProfiler::ProfilerKey>
	{
		std::size_t operator( ) ( const ITAProfiler::ProfilerKey& k ) const
		{
			using std::hash;
			using std::size_t;
			using std::string;

			return ( ( ( hash<string> ( ) ( k.sName ) ^ ( hash<string> ( ) ( k.sFunction ) << 1 ) ) >> 1 ) ^ ( hash<string> ( ) ( k.sFile ) << 1 ) >> 1 ) ^
			       ( hash<std::thread::id> ( ) ( k.iThreadId ) << 1 );
		}
	};
} // namespace std

#endif // INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_KEY