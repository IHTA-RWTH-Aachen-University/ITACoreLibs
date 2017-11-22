#include <ITAFilterbankIIR.h>
#include <ITAException.h>
#include <ITASampleBuffer.h>
#include <ITAFastMath.h>

#include <DspFilters/Dsp.h>

class CITAFilterbankIIRImpl : public CITAFilterbankIIR
{
public:
	CITAFilterbankIIRImpl( const int iBlockLength, const double dSampleRate );
	~CITAFilterbankIIRImpl();
	void Process( const float* pfInputData, float* pfOutputData );
private:
	Dsp::SimpleFilter< Dsp::ChebyshevI::BandStop< 8 >, 1 > m_oFilterInstance;
	float* m_vpfIn[ 1 ];
	int m_iBlockLength;
};

CITAFilterbankIIR* CITAFilterbankIIR::Create( const int iBlockLength, const double dSampleRate )
{
	return new CITAFilterbankIIRImpl( iBlockLength, dSampleRate );
}

CITAFilterbankIIRImpl::CITAFilterbankIIRImpl( const int iBlockLength, const double dSampleRate )
{
	m_oFilterInstance.setup( 8,    // order
		dSampleRate,// sample rate
		900, // center frequency
		200,  // band width
		3 );   // ripple dB

	m_iBlockLength = iBlockLength;
}

CITAFilterbankIIRImpl::~CITAFilterbankIIRImpl()
{
}

void CITAFilterbankIIRImpl::Process( const float* pfInputData, float* pfOutputData )
{
	fm_copy( pfOutputData, pfInputData, m_iBlockLength );
	m_vpfIn[ 0 ] = pfOutputData;
	m_oFilterInstance.process( m_iBlockLength, m_vpfIn );
}
