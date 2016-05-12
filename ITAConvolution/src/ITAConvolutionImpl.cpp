#include "ITAConvolutionImpl.h"

#include <DSMBCConvolver.h>
#include <DSMBCFilter.h>

#include <ITANumericUtils.h>

ITAConvolutionImpl::ITAConvolutionImpl(int src1length, int src2length, int flags)
: m_pConvolver(NULL)
, m_pFilter(NULL)
{
	int iSignallength;
	int iFilterlength;

	// Kürzere Eingabe = Signal, die andere das Filter
	if (src1length < src2length) {
		iSignallength = src2length;
		iFilterlength = src1length;
		m_iFilter = 1;
	} else {
		iSignallength = src1length;
		iFilterlength = src2length;
		m_iFilter = 2;
	}

	// Blocklänge = Nächste Zweierpotenz größer der Filterlänge
	m_iBlocklength = (int) nextPow2( (unsigned int) iFilterlength);
	m_pConvolver = new DSMBCConvolver(m_iBlocklength, iFilterlength);
	m_pConvolver->setFilterExchangeMode( DSMBCConvolver::SWITCH );

	// Filter holen
	m_pFilter = m_pConvolver->requestFilter();
}

ITAConvolutionImpl::~ITAConvolutionImpl() {
	delete m_pConvolver;
}

void ITAConvolutionImpl::convolve(const float* src1,
		                          int src1length,
				                  const float* src2,
		                          int src2length,
				                  float* dest,
								  int destlength) {

	if (!m_pConvolver) return;

	const float* pfInput;
	int iInputLength;

	// Filter laden
	if (m_iFilter == 1) {
		m_pFilter->load(src1, src1length);
		pfInput = src2;
		iInputLength = src2length;
	} else {
		m_pFilter->load(src2, src2length);
		pfInput = src1;
		iInputLength = src1length;
	}
	m_pConvolver->exchangeFilter(m_pFilter);

	// Iterativ durchfalten
	int k = 0;
	while (k<destlength) {
		// Restliche Samples in der Eingabe
		int ri = (std::min)( (std::max)( iInputLength-k, 0 ), m_iBlocklength );

		// Restliche Samples in der Ausgabe
		int ro = (std::min)( (std::max)( destlength-k, 0 ), m_iBlocklength );

		m_pConvolver->process( pfInput + k, ri, dest + k, ro );
		k += ro;
	}
}
