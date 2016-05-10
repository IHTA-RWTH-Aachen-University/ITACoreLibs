// $Id: libsndfileAudiofileWriter.cpp,v 1.5 2009-01-18 02:04:10 stienen Exp $

#include "libsndfileAudiofileWriter.h"

#include <algorithm>
#include <ITAException.h>

#include <algorithm>
#include <locale>

// Voreinstellung: Maximale Größe des Schreibpuffers (in Bytes)
// TODO: Welches ist eine sinnvolle Vorgabe?
#define WRITE_BUFFER_SIZE 1024*1024 // = 1 MB

libsndfileAudiofileWriter::libsndfileAudiofileWriter(std::string sFilename, const ITAAudiofileProperties& props) {
	_pfWriteBuffer = 0;
	_props = props;

	if (sFilename.empty()) ITA_EXCEPT1(INVALID_PARAMETER, "sFilename");
	if (props.eQuantization == ITA_UNKNOWN_QUANTIZATION)
		 ITA_EXCEPT1(INVALID_PARAMETER, "Quantisierung muss explizit angegeben werden");
	if (props.eDomain == ITA_FREQUENCY_DOMAIN)
		 ITA_EXCEPT1(INVALID_PARAMETER, "Frequenzbereich nicht unterstützt");

	// Eigenschaften in SF_INFO-Struktur umsetzen
	SF_INFO info;
	info.frames = 0;
	info.samplerate = (int) props.dSamplerate;
	info.channels = (int) props.uiChannels;
	info.sections = 0;
	info.seekable = 0;
	info.format = 0;

	std::string sSuffix = sFilename.substr(sFilename.find_last_of(".") + 1);
	for (size_t i = 0; i < sSuffix.length(); i++)
		sSuffix[i] = std::toupper(sSuffix.c_str()[i], std::locale());

	if (sSuffix == "WAV")
		info.format |= SF_FORMAT_WAV;
	if ((sSuffix == "AIF") || (sSuffix == "AIFF"))
		info.format |= SF_FORMAT_AIFF;
	if ((sSuffix == "AU") || (sSuffix == "SND"))
		info.format |= SF_FORMAT_AU;
	if ((sSuffix == "RAW") || (sSuffix == "PCM"))
		info.format |= SF_FORMAT_RAW;

	if (info.format == 0)
		ITA_EXCEPT1(INVALID_PARAMETER, "Dateiformat konnte nicht aus dem Dateinamen bestimmt werden");

	switch (props.eQuantization) {
	case ITA_INT16:  info.format |= SF_FORMAT_PCM_16; break;
	case ITA_INT24:  info.format |= SF_FORMAT_PCM_24; break;
	case ITA_INT32:  info.format |= SF_FORMAT_PCM_32; break;
	case ITA_FLOAT:  info.format |= SF_FORMAT_FLOAT; break;
	case ITA_DOUBLE: info.format |= SF_FORMAT_DOUBLE; break;
	}

	// Standard Endian-ness des Dateiformates benutzen
	info.format |= SF_ENDIAN_FILE;

	// Prüfen ob diese Kombination von Merkmalen funktioniert
	if (!sf_format_check(&info))
		ITA_EXCEPT1(INVALID_PARAMETER, "Eigenschaften nicht unterstützt oder kompatibel");

	// Versuchen die Datei zu öffnen
	if (!(_sf = sf_open(sFilename.c_str(), SFM_WRITE, &info)))
		ITA_EXCEPT1(IO_ERROR, sf_strerror(_sf));

	// Kommentar setzen
	if (!props.sComment.empty())
		if (sf_set_string(_sf, SF_STR_COMMENT, props.sComment.c_str()) != 0)
			ITA_EXCEPT1(IO_ERROR, "Kommentar konnte nicht gesetzt werden");

	// Schreibpuffer allozieren (anhand Vorgabe)
	_uiWriteBufferSize = WRITE_BUFFER_SIZE / props.uiChannels;
	_pfWriteBuffer = new float[_uiWriteBufferSize * props.uiChannels];
}

libsndfileAudiofileWriter::~libsndfileAudiofileWriter() {
	delete[] _pfWriteBuffer;
	// Audiodatei schließen, falls diese geöffnet wurde
	if (_sf != 0)
		if (sf_close(_sf) != 0)
			ITA_EXCEPT1(IO_ERROR, "Audiodatei konnte nicht geschlossen werden");
}

void libsndfileAudiofileWriter::write(unsigned int uiLength, std::vector<const float*> vpfSource) {
	if (uiLength == 0) return;

	// Wenn keine Zeiger im Vektor enthalten sind, ist nichts zu tun!
	if (vpfSource.empty()) return;

	// Falls mehr Zeiger im Vektor enthalten sind als Kanäle in der Datei,
	// so wird Sicherheitshalber eine Ausnahme geworfen!
	if (vpfSource.size() > _props.uiChannels)
		ITA_EXCEPT1(IO_ERROR, "Mehr Elemente im Vektor als Kanaele in der Datei");

	// Testen: Alle Zeiger im Vektor = Nullzeiger?
	bool bNull = true;
	for (unsigned int i=0; i<vpfSource.size(); i++)
		if (vpfSource[i]) bNull = false;
	if (bNull) return;

	// Schreibpuffer mit den notwendigen Nullsamples füllen
	for (unsigned int i=0; i<vpfSource.size(); i++)
		if (!vpfSource[i])
			for (unsigned int j=0; j<std::min(uiLength, _uiWriteBufferSize); j++)
				_pfWriteBuffer[j*_props.uiChannels+i] = 0;

	unsigned int n = 0;	// Anzahl geschriebene Samples
	while (n < uiLength) {
		// Wieviele Samples werden in diesem Durchgang geschrieben?
		unsigned int k = std::min(uiLength - n, _uiWriteBufferSize);

		// Daten zusammenstellen (interleaven)
		for (unsigned int i=0; i<vpfSource.size(); i++)
			if (vpfSource[i]) {
				const float* pfData = vpfSource[i];
				for (unsigned int j=0; j<k; j++)
					_pfWriteBuffer[j*_props.uiChannels+i] = pfData[n+j];
			}

		// Daten schreiben
		sf_count_t frames = (sf_count_t) k;
		if (sf_writef_float(_sf, _pfWriteBuffer, frames) != frames)
			ITA_EXCEPT1(IO_ERROR, sf_strerror(_sf));

		n += k;
	}
}
