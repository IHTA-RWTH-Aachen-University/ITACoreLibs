#ifndef INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_DATA
#define INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_DATA

// std includes
#include <cassert>
#include <vector>

// simulation scheduler includes
#include "ITA/SimulationScheduler/profiler/profiler.h"
#include "ITA/SimulationScheduler/profiler/profiler_types.h"

#ifdef WITH_PROFILER

namespace ITA
{
	namespace SimulationScheduler
	{
		namespace Profiler
		{
			const int NUMBER_RESERVED_OBJECTS = 1000000;
			
			///
			/// \brief Profiler data for a section.
			///
			struct ProfileSection
			{
				ProfileSection ( )
				{
					vpStartEndTimes.reserve ( NUMBER_RESERVED_OBJECTS );
				}
				
				void AddSection ( const CSection& oSection )
				{
					vpStartEndTimes.emplace_back ( oSection.m_dBegin, oSection.m_dEnd );
				}

				///
				/// \brief Vector of all intervals of this section.
				///
				std::vector<std::pair<double, double>> vpStartEndTimes;
			};

			///
			/// \brief Profiler data for a EventCount.
			///
			/// This class can be used as a simple event or a counter for events.
			///
			struct ProfileEventCount
			{
				ProfileEventCount ( )
				{
					vTimeStamps.reserve ( NUMBER_RESERVED_OBJECTS );
				}
				
				///
				/// \brief Add another event.
				///
				void operator++( int )
				{
					vTimeStamps.push_back ( ITAClock::getDefaultClock ( )->getTime ( ) );
				}

				///
				/// \brief Vector for the time stamps of this EventCount.
				///
				std::vector<double> vTimeStamps;
			};

			//
			/// \brief Profiler data for a Value.
			///
			/// This class can be used to store a vector of values and their insertion times.
			///
			struct ProfileValue
			{
				ProfileValue ( )
				{
					voValueData.reserve ( NUMBER_RESERVED_OBJECTS );
				}
				
				///
				/// \brief Add a Value to the ProfileValue.
				/// \param valueData the ValueData to be added.
				/// 
				void AddValue ( const ValueData& valueData )
				{
					voValueData.push_back ( valueData );
				}

				///
				/// \brief Get the data of ProfileValue.
				/// \note This fails is the given type does not match the actual type.
				/// \tparam T the desired type of the data.
				/// \return the data of ProfileValue.
				/// 
				template<class T>
				std::vector<std::pair<T, double>> GetData ( double sStartTime ) const
				{
					std::vector<std::pair<T, double>> vData ( voValueData.size ( ) );

					std::transform ( voValueData.begin ( ),
									 voValueData.end ( ),
									 vData.begin ( ),
									 [&] ( const ValueData& data ) -> std::pair<T, double>
					{
						assert ( data.GetType ( ) == StdToDataType<T>::eDataType );

						std::pair<T, double> returnData;
						returnData.first = *std::static_pointer_cast< T >( data.GetValue ( ) );
						returnData.second = data.GetTimeStamp ( ) - sStartTime;

						return returnData;
					} );

					return vData;
				}

				///
				/// \brief Get the DataType of the ProfileValue.
				/// \return the DataType of the ProfileValue.
				/// 
				DataType GetDataType ( ) const
				{
					return voValueData.front ( ).GetType ( );
				}

				///
				/// \brief Get the number of stored values.
				/// \return the number of stored values.
				/// 
				size_t Size ( ) const
				{
					return voValueData.size ( );
				}

			private:
				///
				/// \brief Vector for the ValueData.
				///
				std::vector<ValueData> voValueData;
			};
		} // namespace Profiler
	} // namespace SimulationScheduler
} // namespace ITA

#endif

#endif // INCLUDE_WATCHER_ITA_SIMULATION_SCHEDULER_PROFILER_PROFILER_DATA