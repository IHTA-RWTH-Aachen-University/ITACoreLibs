/*
 *  ITAFFT, eine Wrapper-Bibliothek für schnelle Fouriertransformationen
 *
 *  Autor: Frank Wefers (Frank.Wefers@akustik.rwth-aachen.de)
 *
 *  (c) Copyright Institut für Technische Akustik (ITA), RWTH Aachen
 *
 */

// $Id: MKL10Backend.h,v 1.1 2009-12-14 10:19:17 fwefers Exp $

#ifndef __MKL10_BACKEND_H__
#define __MKL10_BACKEND_H__

#ifdef WITH_MKL10

// Hinweis: Diese Implementierung nutzt derzeit das FFTW3-Interface der MKL

#include <fftw/fftw3.h>
#include <ITAFFTBackend.h>
#include <ITAFFTRealization.h>

class MKL10Realization : public ITAFFTRealization {
public:
	MKL10Realization(int type, int size, float* in, float* out);
	~MKL10Realization();

	void execute();
	void execute(float* in, float* out);

	std::string toString();

private:
	fftwf_plan m_plan;
	int m_type;
	int m_size;
	float* m_out;	// Ausgabepuffer (Wird nur für den Sonderfall NORMALIZED_SPLIT_IFFT_C2R bei execute() benötigt)
	std::string m_sInfo;
};

class MKL10Backend : public ITAFFTBackend {
public:
	static MKL10Backend* getInstance();

	ITAFFTRealization* plan(int type, int size, float* in, float* out);

private:
	static MKL10Backend* m_pInstance;	// Singleton-Instanz
};

#endif // WITH_MKL10

#endif // __MKL10_BACKEND_H__




