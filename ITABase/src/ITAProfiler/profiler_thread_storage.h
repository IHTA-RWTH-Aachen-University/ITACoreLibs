#ifndef INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_THREAD_STORAGE
#define INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_THREAD_STORAGE

// std includes
#include <thread>
#include <unordered_map>
#include <stack>

// simulation scheduler includes
#include "../src/ITA/SimulationScheduler/Profiler/profiler_key.h"
#include "../src/ITA/SimulationScheduler/Profiler/profiler_data.h"

#ifdef WITH_PROFILER

namespace ITA
{
	namespace SimulationScheduler
	{
		namespace Profiler
		{
			struct SProfilerThreadStorage
			{
				///
				/// \brief Record of all ProfileSection%s. 
				/// 
				std::unordered_map<ProfilerKey, ProfileSection> m_mSections;

				///
				/// \brief Record of all ProfileEventCount%s
				/// 
				std::unordered_map<ProfilerKey, ProfileEventCount> m_mEventCount;

				///
				/// \brief Record of all ProfileValues%s
				/// 
				std::unordered_map<ProfilerKey, ProfileValue> m_mValues;

				///
				/// \brief Record of all currently open CSection%s keyed by their thread.
				/// 
				std::unordered_map<std::thread::id, std::stack<std::pair<ProfilerKey, std::reference_wrapper<CSection>>>> m_msOpenSections;

			};
		} // namespace Profiler
	} // namespace SimulationScheduler
} // namespace ITA

#endif

#endif // INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_THREAD_STORAGE