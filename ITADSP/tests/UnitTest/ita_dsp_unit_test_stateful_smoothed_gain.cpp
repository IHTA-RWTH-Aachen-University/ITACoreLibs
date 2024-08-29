#include "test_utils.h"
#include <ITAStatefulSmoothedGain.h>
#include <ITASampleBuffer.h>
#include <vector>


ITASampleBuffer GetConstantSignal( int nSamples, float signalValue )
{
	auto audioBlock = ITASampleBuffer( nSamples );
	for (int idx=0; idx < nSamples; idx++)
		audioBlock[idx] = signalValue;
	
	return audioBlock;
}
void RequireSameSignal( const ITASampleBuffer& audioBlock, const std::vector<float>& targetSignal, double eps = 1e-12 )
{
	for (int idx=0; idx < targetSignal.size(); idx++)
		REQUIRE_THAT( audioBlock[idx], Catch::Matchers::WithinAbs( targetSignal[idx], eps ) );
}

TEST_CASE( "ITADSP::StatefulSmoothedGain::Process", "[ITADSP][StatefulSmoothedGain]" )
{
	std::string mode = GENERATE("InstantGainChange", "ConstantGain", "LinearInterpolation");
	bool bForceInstantGainChange = mode == "InstantGainChange";
	bool bConstantGain = mode == "ConstantGain";

	const double startGain = bConstantGain ? 1.0 : 0.0;
	const double endGain = 1.0;
	const int nSamples = 10;
	const float signalValue = 2.0f;

	std::vector<float> targetSignal( nSamples, signalValue );
	if (!bForceInstantGainChange && !bConstantGain)
		targetSignal = { 0.0f, 0.2f, 0.4f, 0.6f, 0.8f, 1.0f, 1.2f, 1.4f, 1.6f, 1.8f };
	
	ITASampleBuffer inputBlock  = GetConstantSignal( nSamples, signalValue );
	ITASampleBuffer outputBlock = ITASampleBuffer( nSamples );

	auto smoothedGain = ITA::DSP::StatefulSmoothedGain( startGain );
	smoothedGain.SetGain( endGain, bForceInstantGainChange );

	SECTION("InputToOutput")
	{
		smoothedGain.Process( inputBlock, outputBlock );
		RequireSameSignal( outputBlock, targetSignal );
	}
	SECTION("InputOverwrite")
	{
		smoothedGain.Process( inputBlock );
		RequireSameSignal( inputBlock, targetSignal );
	}
	SECTION("InputToInput")
	{
		smoothedGain.Process( inputBlock, inputBlock );
		RequireSameSignal( inputBlock, targetSignal );
	}
}