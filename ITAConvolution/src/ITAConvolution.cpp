#include <ITAConvolution.h>

#include <cstdlib>
#include "ITAConvolutionImpl.h"


ITAConvolution::ITAConvolution() : m_pImpl(NULL) {}

ITAConvolution::ITAConvolution(int src1length, int src2length, int flags) : m_pImpl(NULL) {
	plan(src1length, src2length, flags);
}

ITAConvolution::~ITAConvolution() {
	delete m_pImpl;
}

void ITAConvolution::plan(int src1length,
	                      int src2length,
						  int flags) {
	if (m_pImpl) {
		delete m_pImpl;
		m_pImpl = NULL;
	}

	m_pImpl = new ITAConvolutionImpl(src1length, src2length, flags);
}

bool ITAConvolution::isPlanned() const {
	return (m_pImpl != NULL);
}

void ITAConvolution::convolve(const float* src1, int src1length, const float* src2, int src2length, float* dest, int destlength) {
	if (m_pImpl) m_pImpl->convolve(src1, src1length, src2, src2length, dest, destlength);
}
