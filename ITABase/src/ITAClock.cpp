#include "ITAClock.h"

#ifdef WIN32
#	include <ITAWinPCClock.h>
#else
#	include <chrono>

namespace
{
	class ChronoClock final : public ITAClock
	{
		using Clock = std::chrono::steady_clock;
		const Clock::time_point m_origin = Clock::now( );

	public:
		std::string getName( ) const override { return "std::chrono::steady_clock"; }
		double getResolution( ) const override
		{
			return static_cast<double>( Clock::period::num ) / Clock::period::den;
		}
		double getFrequency( ) const override { return 1.0 / getResolution( ); }
		double getTime( ) override
		{
			return std::chrono::duration<double>( Clock::now( ) - m_origin ).count( );
		}
	};
}
#endif

ITAClock* ITAClock::getDefaultClock( )
{
#ifdef WIN32
	return ITAWinPCClock::getInstance( );
#else
	static ChronoClock clock;
	return &clock;
#endif
}
