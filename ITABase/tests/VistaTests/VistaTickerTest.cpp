#include <VistaInterProcComm/Concurrency/VistaTicker.h>
#include <VistaBase/VistaTimeUtils.h>

#include <iostream>

using namespace std;

class TickerCallback : public VistaTicker::AfterPulseFunctor
{
public:
	inline bool operator()()
	{
		cout << "Ticker callback called" << endl;
		return true;
	};

	int nGranularityMS;
};

int main( int, char** )
{
	VistaTicker oTicker;
	
	TickerCallback oCallback;
	oCallback.nGranularityMS = oTicker.GetGranularity();

	VistaTicker::TriggerContext oTickerContext( oTicker.GetGranularity(), true );
	oTicker.SetAfterPulseFunctor( &oCallback ); 
	oTicker.AddTrigger( &oTickerContext );

	oTicker.StartTicker();
	
	VistaTimeUtils::Sleep( int( 5*1e3 ) );

	oTicker.StopTicker();
	oTicker.RemTrigger( &oTickerContext );
	oTicker.SetAfterPulseFunctor( NULL ); // Otherwise Ticker will delete callback instance
		
	return 0;
}
