// $Id: libsndfileAudiofileReader.h,v 1.3 2006-05-21 12:29:29 wefers Exp $

#ifndef __LIBSNDFILE_AUDIOFILEREADER_INCLUDED__
#define __LIBSNDFILE_AUDIOFILEREADER_INCLUDED__

#include <ITAAudiofileReader.h>
#include <sndfile.h>

class libsndfileAudiofileReader : public ITAAudiofileReader
{
public:
	libsndfileAudiofileReader(std::string sFilename);
	~libsndfileAudiofileReader();

	void seek(unsigned int uiOffset);
	void read(unsigned int uiLength, std::vector<float*> vpfDest);

private:
	SNDFILE* _sf;					// Handle des Sndfile
	unsigned int _uiReadBufferSize; // Größe des Lesepuffers
	float* _pfReadBuffer;			// Lesepuffer für das Deinterleaving
};

#endif
