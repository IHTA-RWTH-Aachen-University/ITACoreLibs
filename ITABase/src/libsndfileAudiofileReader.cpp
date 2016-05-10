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
   |  File:     libsndfileAudiofileReader.cpp                              |
   |  Purpose:  Leser-Realisierung mittels libsndfile                      |
   |  Authors:  Frank Wefers                                               |
   |                                                                       |
   +-----------------------------------------------------------------------+
*/
// $Id: libsndfileAudiofileReader.cpp,v 1.4 2006-05-21 12:29:29 wefers Exp $

#include "libsndfileAudiofileReader.h"

#include <algorithm>
#include <ITAException.h>

#include <algorithm>
#include <sys/stat.h>

// Voreinstellung: Maximale Größe des Lesepuffers (in Bytes)
// TODO: Welches ist eine sinnvolle Vorgabe?
#define MAX_READ_BUFFER_SIZE 1024*1024 // = 1 MB

libsndfileAudiofileReader::libsndfileAudiofileReader(std::string sFilename) {
	_pfReadBuffer = 0;

	// libsndfile kann keinen expliziten "File-Not-Found"-Fehler(code) zurückgeben.
	// Da solch eine Ausgabe aber erwünscht ist, stricken wir uns einen Test von Hand:
	struct stat buf;
	if (stat(sFilename.c_str(), &buf) != 0)
		ITA_EXCEPT1(FILE_NOT_FOUND, "Datei \"" + sFilename + "\" nicht gefunden");

	// Versuchen die Datei zu öffnen
	SF_INFO info;
	if (!(_sf = sf_open(sFilename.c_str(), SFM_READ, &info))) {
		/* DEBUG:
		printf("error: %d\n", sf_error(_sf));
		printf("perror: %d\n", sf_perror(_sf));
		printf("strerror: %s\n", sf_strerror(_sf));
		printf("error_number(error): %s\n", sf_error_number(sf_error(_sf)));
		printf("error_number(perror): %s\n", sf_error_number(sf_perror(_sf)));
		*/
		ITA_EXCEPT1(IO_ERROR, sf_error_number(sf_error(_sf)));
	}

	_uiChannels = (unsigned int) info.channels;
	_dSamplerate = (double) info.samplerate;	
	_uiLength = (unsigned int) info.frames;
	_uiCursor = 0;

	// Datentyp bestimmen
	_eQuantization = ITA_UNKNOWN_QUANTIZATION;
	if ((info.format & SF_FORMAT_PCM_16) == SF_FORMAT_PCM_16)
		_eQuantization = ITA_INT16;
	if ((info.format & SF_FORMAT_PCM_24) == SF_FORMAT_PCM_24)
		_eQuantization = ITA_INT24;
	if ((info.format & SF_FORMAT_PCM_32) == SF_FORMAT_PCM_32)
		_eQuantization = ITA_INT32;
	if ((info.format & SF_FORMAT_FLOAT) == SF_FORMAT_FLOAT)
		_eQuantization = ITA_FLOAT;
	if ((info.format & SF_FORMAT_DOUBLE) == SF_FORMAT_DOUBLE)
		_eQuantization = ITA_DOUBLE;

	// Dieser Lader unterstützt nur den Zeitbereich
	_eDomain = ITA_TIME_DOMAIN;

	// Kommentar suchen
	const char* pszComment = sf_get_string(_sf, SF_STR_COMMENT);
	_sComment = (pszComment ? pszComment : "");

	// Lesepuffer allozieren (Maximal die Vorgabe)
	_uiReadBufferSize = std::min(MAX_READ_BUFFER_SIZE / _uiChannels, _uiLength);
	_pfReadBuffer = new float[_uiReadBufferSize * _uiChannels];
}

libsndfileAudiofileReader::~libsndfileAudiofileReader() {
	delete[] _pfReadBuffer;
	// Audiodatei schließen, falls diese geöffnet wurde
	if (_sf != 0)
		if (sf_close(_sf) != 0) 
			ITA_EXCEPT1(IO_ERROR, "Audiodatei konnte nicht geschlossen werden");
}

void libsndfileAudiofileReader::seek(unsigned int uiOffset) {
	sf_count_t offset = (sf_count_t) uiOffset;
	if (sf_seek(_sf, offset, SEEK_SET) != offset)
		ITA_EXCEPT1(IO_ERROR, "Seek failed");
}

void libsndfileAudiofileReader::read(unsigned int uiLength, std::vector<float*> vpfDest) {
	if (uiLength == 0) return;

	// Leseanforderung über das Ende der Datei hinaus?
	if (uiLength > (_uiLength - _uiCursor))
		ITA_EXCEPT1(IO_ERROR, "Versuch über das Ende der Datei hinaus zu lesen");

	// Wenn keine Zeiger im Vektor enthalten sind, ist nichts zu tun!
	if (vpfDest.empty()) return;

	// Falls mehr Zeiger im Vektor enthalten sind als Kanäle in der Datei,
	// so wird Sicherheitshalber eine Ausnahme geworfen!
	if (vpfDest.size() > _uiChannels)
		ITA_EXCEPT1(IO_ERROR, "Mehr Elemente im Vektor als Kanaele in der Datei");

	bool bNull = true; // Für den Test: Alle Zeiger im Vektor = Nullzeiger?
	unsigned int n = 0;	// Anzahl gelesene Samples

	while (n < uiLength) {
		// Wieviele Samples werden in diesem Durchgang gelesen?
		unsigned int k = std::min(uiLength - n, _uiReadBufferSize);

		// Daten lesen
		sf_count_t frames = (sf_count_t) k;
		if (sf_readf_float(_sf, _pfReadBuffer, frames) != frames)
			ITA_EXCEPT1(IO_ERROR, sf_strerror(_sf));

		// Gelesene Daten deinterleaven
		for (unsigned int i=0; i<vpfDest.size(); i++)
			if (vpfDest[i]) {
				bNull = false;
				float* pfData = vpfDest[i];
				for (unsigned int j=0; j<k; j++)
					pfData[n+j] = _pfReadBuffer[j*_uiChannels+i];
			}

		// Alle enthaltenen Zeiger = Nullzeiger?
		// Dann abbrechen, aber an die Zielstelle seeken (Wichtig!!!)
		if (bNull) {
			sf_count_t offset = (sf_count_t) (_uiCursor + uiLength);
			if (sf_seek(_sf, offset, SEEK_SET) != offset)
				ITA_EXCEPT1(IO_ERROR, "Seek failed");
			return;
		}

		n += k;
	}
}
