/*
 *  ITAFFT, eine Wrapper-Bibliothek für schnelle Fouriertransformationen
 *
 *  Autor: Frank Wefers (Frank.Wefers@akustik.rwth-aachen.de)
 *
 *  (c) Copyright 2008 Institut für Technische Akustik (ITA), RWTH Aachen
 *
 */

// $Id: ITAFFTFactory.h,v 1.1 2008-02-07 19:14:44 fwefers Exp $

#ifndef INCLUDE_WATCHER_ITA_FFT_FACTORY
#define INCLUDE_WATCHER_ITA_FFT_FACTORY

// Vorwärtsdeklarationen
class ITAFFT;

/* Diese abstrakte Klasse definiert die Schnittstelle für die Erzeugung
 * von Instanzen der Klasse ITAFFT. Sie wird von den Backends implementiert.
 */

class ITAFFTFactory {
public:
	virtual ~ITAFFTFactory() {};

	virtual ITAFFT* plan_dft(float* in, float* out, int size, int flags)=0;
	virtual ITAFFT* plan_idft(float* in, float* out, int size, int flags)=0;
	virtual ITAFFT* plan_dft_r2c(float* in, float* out, int size, int flags)=0;
	virtual ITAFFT* plan_idft_c2r(float* in, float* out, int size, int flags)=0;
};

#endif // INCLUDE_WATCHER_ITA_FFT_FACTORY