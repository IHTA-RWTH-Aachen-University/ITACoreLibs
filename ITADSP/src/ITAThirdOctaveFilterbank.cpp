#include <ITAThirdOctaveFilterbank.h>

#include <ITAThirdOctaveFilterbankFIR.h>
#include <ITAThirdOctaveFilterbankIIR.h>

#include <cassert>

CITAThirdOctaveFilterbank* CITAThirdOctaveFilterbank::Create( const double dSampleRate, const int iBlockLength, const	int iMethod )
{
	switch( iMethod )
	{
	case FIR_SPLINE_LINEAR_PHASE:
		return new CITAThirdOctaveFilterbankFIR( dSampleRate, iBlockLength );
	case IIR_BIQUADS_ORDER10:
		return new CITAThirdOctaveFilterbankIIR( dSampleRate, iBlockLength );
	default:
		assert( false );
		return nullptr;
	}
}
