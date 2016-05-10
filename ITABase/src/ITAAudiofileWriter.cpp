#include <ITAAudiofileWriter.h>

#include <ITAException.h>

#include <ITASampleBuffer.h>
#include <ITASampleFrame.h>
#include "libsndfileAudiofileWriter.h"

ITAAudiofileWriter* ITAAudiofileWriter::create(std::string sFilename, const ITAAudiofileProperties& props) {
	return new libsndfileAudiofileWriter(sFilename, props);
}

ITAAudiofileWriter::~ITAAudiofileWriter() { };

void ITAAudiofileWriter::write(unsigned int uiLength, std::vector<float*> vpfSource) {
	// const entfernen
	write(uiLength, *reinterpret_cast< std::vector<const float*>* >( &vpfSource ));
}

void ITAAudiofileWriter::write(const ITASampleFrame* psfSource) {
	if (!psfSource)
		ITA_EXCEPT1(INVALID_PARAMETER, "Nullpointer argument");

	write(psfSource, psfSource->length(), 0);
}

void ITAAudiofileWriter::write(const ITASampleFrame* psfSource, int iNumSamples, int iOffset) {
	if (!psfSource)
		ITA_EXCEPT1(INVALID_PARAMETER, "Nullpointer argument");

	if ((iOffset+iNumSamples) > psfSource->length())
		ITA_EXCEPT1(INVALID_PARAMETER, "Number of samples and offset exceed sample frame range");

	// Datenzeiger aufsetzen
	std::vector<const float*> vpfData(psfSource->channels());
	for (int i=0; i<psfSource->channels(); i++) vpfData[i] = (*psfSource)[i].GetData() + iOffset;

	// Schreiben mit der Variante std::vector<const float*>
	write(iNumSamples, vpfData);
}

void writeAudiofile(std::string sFilename, const ITAAudiofileProperties& props, std::vector<const float*>& vpfSource) {
	ITAAudiofileWriter* pWriter = ITAAudiofileWriter::create(sFilename, props);
	try {
		pWriter->write(props.uiLength, vpfSource);
	} catch (...) {
		delete pWriter;
		throw;
	}
	delete pWriter;
}

void writeAudiofile(std::string sFilename, const ITAAudiofileProperties& props, std::vector<float*>& vpfSource) {
	writeAudiofile(sFilename, props, reinterpret_cast< std::vector<const float*>& >( vpfSource ));
}

void writeAudiofile(std::string sFilename, const float* pfData, unsigned int uiLength, double dSamplerate, ITAQuantization eQuantization) {
	ITAAudiofileProperties props;
	props.uiChannels = 1;
	props.uiLength = uiLength;
	props.dSamplerate = dSamplerate;
	props.eDomain = ITA_TIME_DOMAIN;
	props.eQuantization = eQuantization;
	props.sComment = "";

	std::vector<const float*> data(1);
	data[0] = pfData;

	ITAAudiofileWriter* writer = ITAAudiofileWriter::create(sFilename, props);
	try {
		writer->write(props.uiLength, data);
	} catch (...) {
		delete writer;
		throw;
	}
	delete writer;
}

void writeAudiofile(std::string sFilename, const float* pfDataCh0, const float* pfDataCh1, unsigned int uiLength, double dSamplerate, ITAQuantization eQuantization) {
	ITAAudiofileProperties props;
	props.uiChannels = 2;
	props.uiLength = uiLength;
	props.dSamplerate = dSamplerate;
	props.eDomain = ITA_TIME_DOMAIN;
	props.eQuantization = eQuantization;
	props.sComment = "";

	std::vector<const float*> data(2);
	data[0] = pfDataCh0;
	data[1] = pfDataCh1;

	ITAAudiofileWriter* writer = ITAAudiofileWriter::create(sFilename, props);
	try {
		writer->write(props.uiLength, data);
	} catch (...) {
		delete writer;
		throw;
	}
	delete writer;
}

void writeAudiofile(std::string sFilename, const ITASampleBuffer* psbData, double dSamplerate, ITAQuantization eQuantization) {
	ITAAudiofileProperties props;
	props.uiChannels = 1;
	props.uiLength = (unsigned int) psbData->GetLength();
	props.dSamplerate = dSamplerate;
	props.eDomain = ITA_TIME_DOMAIN;
	props.eQuantization = eQuantization;
	props.sComment = "";

	std::vector<const float*> data(1);
	data[0] = psbData->GetData();

	ITAAudiofileWriter* writer = ITAAudiofileWriter::create(sFilename, props);
	try {
		writer->write(props.uiLength, data);
	} catch (...) {
		delete writer;
		throw;
	}
	delete writer;
}

void writeAudiofile(std::string sFilename, const ITASampleFrame* psfData, double dSamplerate, ITAQuantization eQuantization) {
	ITAAudiofileProperties props;
	props.uiChannels = (unsigned int) psfData->channels();
	props.uiLength = (unsigned int) psfData->length();
	props.dSamplerate = dSamplerate;
	props.eDomain = ITA_TIME_DOMAIN;
	props.eQuantization = eQuantization;
	props.sComment = "";

	std::vector<const float*> data(psfData->channels());
	for (int i=0; i<psfData->channels(); i++) data[i] = const_cast<float*>( (*psfData)[i].GetData() );

	ITAAudiofileWriter* writer = ITAAudiofileWriter::create(sFilename, props);
	try {
		writer->write(props.uiLength, data);
	} catch (...) {
		delete writer;
		throw;
	}
	delete writer;
}

