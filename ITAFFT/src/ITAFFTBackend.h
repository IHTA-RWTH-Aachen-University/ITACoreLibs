/*
 *  ITAFFT, eine Wrapper-Bibliothek für schnelle Fouriertransformationen
 *
 *  Autor: Frank Wefers (Frank.Wefers@akustik.rwth-aachen.de)
 *
 *  (c) Copyright Institut für Technische Akustik (ITA), RWTH Aachen
 *
 */

// $Id: ITAFFTBackend.h,v 1.2 2009-02-10 22:37:42 stienen Exp $

#ifndef INCLUDE_WATCHER_ITA_FFT_BACKEND
#define INCLUDE_WATCHER_ITA_FFT_BACKEND

#include <string>

// Vorwärtsdeklarationen
class ITAFFTRealization;

// Diese abstrakte Klasse definiert die Schnittstelle für die Erzeugung
// von Realisierungen von FFTs, wie sie die Backends bereitstellen.

class ITAFFTBackend {
public:
	virtual ~ITAFFTBackend() {};

	// Planungsmethode wie in der Klasse ITAFFT
	virtual ITAFFTRealization* plan(int type, int size, float* in, float* out, unsigned int uiFlags)=0;
};

#endif // INCLUDE_WATCHER_ITA_FFT_BACKEND
