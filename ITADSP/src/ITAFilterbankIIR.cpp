#include <ITAFilterbankIIR.h>
#include <ITAException.h>
#include <ITASampleBuffer.h>
#include <ITAFastMath.h>

#include <DspFilters/Dsp.h>

const int iOrder = 16;

class CITAFilterbankIIRImpl : public CITAFilterbankIIR
{
public:
	CITAFilterbankIIRImpl( const int iBlockLength, const double dSampleRate );
	~CITAFilterbankIIRImpl();
	void Process( const float* pfInputData, float* pfOutputData );
private:
	Dsp::Butterworth::BandShelf< iOrder > m_oFilterInstance;
	float* m_vpfIn[ 1 ];
	int m_iBlockLength;
};

CITAFilterbankIIR* CITAFilterbankIIR::Create( const int iBlockLength, const double dSampleRate )
{
	return new CITAFilterbankIIRImpl( iBlockLength, dSampleRate );
}

CITAFilterbankIIRImpl::CITAFilterbankIIRImpl( const int iBlockLength, const double dSampleRate )
{
	float fCenterFrequency = 500.0f;
	float fFrequencyWidth = 20.0f;
	m_oFilterInstance.setup( iOrder, dSampleRate, fCenterFrequency, fFrequencyWidth, 3.0f );

	m_iBlockLength = iBlockLength;
}

CITAFilterbankIIRImpl::~CITAFilterbankIIRImpl()
{
}

void CITAFilterbankIIRImpl::Process( const float* pfInputData, float* pfOutputData )
{
	fm_copy( pfOutputData, pfInputData, m_iBlockLength );
	m_vpfIn[ 0 ] = pfOutputData;
	Dsp::Butterworth::BandShelf::StateType oState;
	m_oFilterInstance.process( m_iBlockLength, m_vpfIn, oState );
}
