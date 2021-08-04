#ifndef INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_THREAD_STORAGE
#define INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_THREAD_STORAGE

// std includes
#include <stack>
#include <thread>
#include <unordered_map>

// simulation scheduler includes
#include "profiler_data.h"
#include "profiler_key.h"

#ifdef WITH_PROFILER

namespace ITAProfiler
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
} // namespace ITAProfiler

#endif

#endif // INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_THREAD_STORAGE