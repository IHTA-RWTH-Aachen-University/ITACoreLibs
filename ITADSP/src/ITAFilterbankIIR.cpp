#include <ITAFilterbankIIR.h>
#include <ITAException.h>
#include <ITASampleBuffer.h>
#include <ITAFastMath.h>

#include <DspFilters/Dsp.h>

typedef Dsp::Filter ITAIIRFilter;

// Implementation class definition

class CITAFilterbankIIRImpl : public CITAFilterbankIIR
{
public:
	CITAFilterbankIIRImpl( const int iBlockLength, const double dSampleRate );
	~CITAFilterbankIIRImpl();
	void Process( const float* pfInputData, float* pfOutputData );
private:
	ITAIIRFilter* m_pFilterInstance;
	float* m_vpfIn[ 1 ];
	int m_iBlockLength;
};


// Factory of super class

CITAFilterbankIIR* CITAFilterbankIIR::Create( const int iBlockLength, const double dSampleRate )
{
	return new CITAFilterbankIIRImpl( iBlockLength, dSampleRate );
}


// Actual implementation

CITAFilterbankIIRImpl::CITAFilterbankIIRImpl( const int iBlockLength, const double dSampleRate )
	: m_pFilterInstance( NULL )
{
	//m_pFilterInstance = new Dsp::SmoothedFilterDesign< Dsp::RBJ::Design::BandPass1, 1 >( 1024 );
	//m_pFilterInstance = new Dsp::SmoothedFilterDesign< Dsp::Butterworth::BandPass< iOrder >, 1, Dsp::DirectFormII >( 1024 );
	float fCenterFrequency = 4000.0f;
	float fFrequencyWidth = 800.0f;
	//m_oFilterInstance.setup( iOrder, dSampleRate, fCenterFrequency, fFrequencyWidth, 3.0f );
	/*
	Dsp::Params params;
	params[ 0 ] = dSampleRate; // sample rate
	params[ 1 ] = iOrder;
	params[ 2 ] = 1000.0;
	params[ 3 ] = 120.0f;
	//m_pFilterInstance->setParams( params );
	*/

	const int iOrder = 8;
	m_pFilterInstance = new Dsp::SmoothedFilterDesign< Dsp::Butterworth::Design::BandPass< iOrder >, 1, Dsp::DirectFormII >( 1024 );
	Dsp::Params params;
	params[ 0 ] = 44100; // sample rate
	params[ 1 ] = iOrder; // order
	params[ 2 ] = fCenterFrequency; // center frequency
	params[ 3 ] = fFrequencyWidth; // band width
	m_pFilterInstance->setParams( params );

	m_iBlockLength = iBlockLength;
}

CITAFilterbankIIRImpl::~CITAFilterbankIIRImpl()
{
	delete m_pFilterInstance;
}

void CITAFilterbankIIRImpl::Process( const float* pfInputData, float* pfOutputData )
{
	fm_copy( pfOutputData, pfInputData, m_iBlockLength );
	m_vpfIn[ 0 ] = pfOutputData;
	m_pFilterInstance->process( m_iBlockLength, m_vpfIn );
}
