// $Id: ITAAudiofileReader.cpp,v 1.5 2008-03-20 13:28:39 fwefers Exp $

#include <ITAAudiofileReader.h>

#include <ITAException.h>
#include <VistaTools/VistaFileSystemFile.h>

#include "libsndfileAudiofileReader.h"

ITAAudiofileReader* ITAAudiofileReader::create(std::string sFilename)
{
	VistaFileSystemFile oFile( sFilename );
	// Check if the file exists
	if( oFile.Exists() == false ) 
		ITA_EXCEPT1(FILE_NOT_FOUND, std::string("Audiofile \"") + sFilename + std::string("\" not found"));
		
	return new libsndfileAudiofileReader(sFilename);
}

ITAAudiofileReader::~ITAAudiofileReader() { };

ITAAudiofileProperties ITAAudiofileReader::getAudiofileProperties() const {
	ITAAudiofileProperties result;
	result.dSamplerate = _dSamplerate;
	result.eDomain = _eDomain;
	result.eQuantization = _eQuantization;
	result.sComment = _sComment;
	result.uiChannels = _uiChannels;
	result.uiLength = _uiLength;
	return result;
}

ITAQuantization ITAAudiofileReader::getQuantization() const { return _eQuantization; }
ITADomain ITAAudiofileReader::getDomain() const { return _eDomain; }
unsigned int ITAAudiofileReader::getNumberOfChannels() const { return _uiChannels; }
double ITAAudiofileReader::getSamplerate() const { return _dSamplerate; }
unsigned int ITAAudiofileReader::getLength() const { return _uiLength; }
unsigned int ITAAudiofileReader::getCursor() const { return _uiCursor; }
std::string ITAAudiofileReader::getComment() const { return _sComment; }

std::vector<float*> ITAAudiofileReader::read(unsigned int uiLength) {
	// Fehler mit der Länge bereits vor dem Allozieren abfangen!
	if (uiLength > (_uiLength - _uiCursor))
		ITA_EXCEPT1(IO_ERROR, "Versuch über das Ende der Datei hinaus zu lesen");

	// Puffer allozieren
	std::vector<float*> vpfResult;
	for (unsigned int i=0; i<_uiChannels; i++)
		vpfResult.push_back(new float[uiLength]);

	// Daten lesen
	try {
		read(uiLength, vpfResult);
	} catch (...) {
		for (unsigned int i=0; i<vpfResult.size(); i++) delete[] vpfResult[i];
		throw;
	}

	return vpfResult;
}

void sneakAudiofile(std::string sFilename, ITAAudiofileProperties& props) {
	ITAAudiofileReader* pReader = ITAAudiofileReader::create(sFilename);
	props = pReader->getAudiofileProperties();
	delete pReader;
}

std::vector<float*> readAudiofile(std::string sFilename, ITAAudiofileProperties& props) {
	ITAAudiofileReader* pReader = ITAAudiofileReader::create(sFilename);
	props = pReader->getAudiofileProperties();
	std::vector<float*> vpfResult;
	try {
		vpfResult = pReader->read(pReader->getLength());
	} catch (...) {
		delete pReader;
		throw;
	}
	delete pReader;
	return vpfResult;
}

void readAudiofile(std::string sFilename, ITAAudiofileProperties& props, std::vector<float*>& vpfData) {
	ITAAudiofileReader* pReader = ITAAudiofileReader::create(sFilename);
	props = pReader->getAudiofileProperties();
	try {
		pReader->read(pReader->getLength(), vpfData);
	} catch (...) {
		delete pReader;
		throw;
	}
	delete pReader;
}
