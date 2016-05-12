// $Id: ITAConvolutionImpl.h,v 1.1 2010-04-21 21:15:14 fwefers Exp $

#ifndef __ITA_CONVOLUTION_IMPL_H__
#define __ITA_CONVOLUTION_IMPL_H__

#include <ITAConvolution.h>

// Vorwärtsdeklarationen
class DSMBCConvolver;
class DSMBCFilter;

// Implementierungsklasse der Faltungsklasse ITAConvolution
class ITAConvolutionImpl : public ITAConvolution {
public:
	//! Konstruktor
	ITAConvolutionImpl(int src1length,
		               int src2length,
				       int flags);

	//! Destruktor
	virtual ~ITAConvolutionImpl();

	//! Faltungsmethode
	virtual void convolve(const float* src1,
		                  int src1length,
				          const float* src2,
		                  int src2length,
				          float* dest,
				          int destlength);

private:
	DSMBCConvolver* m_pConvolver;
	DSMBCFilter* m_pFilter;
	int m_iFilter;			// Index welche Eingabe der Filter ist (src1|src2)
	int m_iBlocklength;
};

#endif // __ITA_CONVOLUTION_IMPL_H__
