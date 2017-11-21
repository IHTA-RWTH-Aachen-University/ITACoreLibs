#include <ITAFilterbankIIR.h>
#include <ITAException.h>

#include <DspFilters/Dsp.h>

class CITAFilterbankIIRImpl : public CITAFilterbankIIR
{
public:
	CITAFilterbankIIRImpl();
	~CITAFilterbankIIRImpl();
	void Process( const float* pfInputData, float* pfOutputData, const int iNumSamples );
private:
	Dsp::SimpleFilter< Dsp::ChebyshevI::BandStop < 3 >, 2 > m_oFilterInstance;
};

CITAFilterbankIIR* CITAFilterbankIIR::Create()
{
	return new CITAFilterbankIIRImpl();
}

CITAFilterbankIIRImpl::CITAFilterbankIIRImpl()
{
	m_oFilterInstance.setup( 3,    // order
		44100,// sample rate
		4000, // center frequency
		880,  // band width
		1 );   // ripple dB
}

CITAFilterbankIIRImpl::~CITAFilterbankIIRImpl()
{
}

void CITAFilterbankIIRImpl::Process( const float* pfInputData, float* pfOutputData, const int iNumSamples )
{
	float* vpfIn[ 1 ];
	vpfIn[ 0 ] = ( float* ) pfInputData;
	m_oFilterInstance.process( iNumSamples, vpfIn );
}
