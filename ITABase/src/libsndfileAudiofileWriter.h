/*
   +-----------------------------------------------------------------------+
   |                                                                       |
   |  ITAFileIO  C++-Bibliothek zum Lesen und Schreiben von Audiodateien   |
   |                                                                       |
   |  (c) Copyright Institut für technische Akustik (ITA)                  |
   |      RWTH Aachen University of Technology                             |
   |                                                                       |
   +-----------------------------------------------------------------------+
   |                                                                       |
   |  File:     libsndfileAudiofileWriter.h                                |
   |  Purpose:  Schreiber-Realisierung mittels libsndfile                  |
   |  Authors:  Frank Wefers                                               |
   |                                                                       |
   +-----------------------------------------------------------------------+
*/
// $Id: libsndfileAudiofileWriter.h,v 1.3 2006-05-21 12:29:29 wefers Exp $

#ifndef __LIBSNDFILE_AUDIOFILEWRITER_INCLUDED__
#define __LIBSNDFILE_AUDIOFILEWRITER_INCLUDED__

#include "ITAAudiofileWriter.h"
#include <sndfile.h>

class libsndfileAudiofileWriter : public ITAAudiofileWriter {
public:
	libsndfileAudiofileWriter(std::string sFilename,
		                      const ITAAudiofileProperties& props);
	~libsndfileAudiofileWriter();

	void write(unsigned int uiLength, std::vector<const float*> vpfSource);

private:
	ITAAudiofileProperties _props;		// Eigenschaften
	SNDFILE* _sf;						// Handle des Sndfile
	unsigned int _uiWriteBufferSize;	// Größe des Schreibpuffers
	float* _pfWriteBuffer;				// Schreibpuffer für das Interleaving
};

#endif
