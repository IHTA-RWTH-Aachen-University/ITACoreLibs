/*
* ----------------------------------------------------------------
*
*		ITA core libs
*		(c) Copyright Institute of Technical Acoustics (ITA)
*		RWTH Aachen University, Germany, 2015-2016
*
* ----------------------------------------------------------------
*				    ____  __________  _______
*				   //  / //__   ___/ //  _   |
*				  //  /    //  /    //  /_|  |
*				 //  /    //  /    //  ___   |
*				//__/    //__/    //__/   |__|
*
* ----------------------------------------------------------------
*
*/
// $Id: ITAAudiofileReader.h,v 1.3 2006-05-21 12:29:29 wefers Exp $

#ifndef INCLUDE_WATHER_ITA_AUDIOFILE_READER
#define INCLUDE_WATHER_ITA_AUDIOFILE_READER

#include <ITABaseDefinitions.h>
#include <ITAAudiofileCommon.h>

// Includes der Standard Template Library (STL)
#include <string>
#include <vector>

/**
 * Abstrakte Klasse welche allgemeine Leser für Audiodateien realisiert
 */
class ITA_BASE_API ITAAudiofileReader
{
public:
	//! Factory-Method (Lader erzeugen)
	/**
	 * \note Gibt niemals NULL zurück. Löst aber ggf. eine ITAException aus
	 */
	static ITAAudiofileReader* create(std::string sFilename);

	//! Destruktor
	virtual ~ITAAudiofileReader();

	//! Eigenschaften zurückgeben
	ITAAudiofileProperties getAudiofileProperties() const;

	//! Quantisierungstyp zurückgeben
	ITAQuantization getQuantization() const;
	
	//! Domäne zurückgeben
	ITADomain getDomain() const;

	//! Anzahl der Kanäle zurückgeben
	unsigned int getNumberOfChannels() const;

	//! Samplerate zurückgeben
	double getSamplerate() const;

	//! Länge der Audiodatei in Samples zurückgeben
	unsigned int getLength() const;

	//! Aktuelle Position in der Audiodatei zurückgeben
	unsigned int getCursor() const;

	//! Kommentar der Audio zurückgeben
	std::string getComment() const;

	//! An eine Position in der Datei springen
	virtual void seek(unsigned int uiOffset)=0;

	//! Lesen und Zielpuffer erzeugen
	/**
	 * Ließt uiLength Samples aus der Audiodatei in Float-Puffer,
	 * welche automatisch von der Methode erzeugt werden. Die Anzahl
	 * der Float-Puffer ist gleich der Anzahl der Kanäle der Audiodatei.
	 * 
	 * \param uiLength Anzahl der zu lesenden Samples
	 * \return Vektor mit den Allozierten und mit Daten gefüllten Float-Puffern
	 *
	 * \note Im Fehlerfall löst die Methode eine Ausnahme des Typs ITAException aus
	 */
	std::vector<float*> read(unsigned int uiLength);

	//! Lesen in vorgegebene Zielpuffer
	/**
	 * Ließt uiLength Samples aus der Audiodatei in Float-Puffer,
	 * welche der Methode als Parameter übergeben werden. Die Anzahl
	 * der Float-Puffer ist muss <b>nicht</b> gleich der Anzahl der Kanäle
	 * der Audiodatei sein, darf diese Anzahl aber nicht überschreiten.
	 * Enthält der übergebene Vektor weniger Zeiger als die Audiodatei
	 * Kanäle hat, werden nur die ersten Kanäle gelesen.
	 * Ferner kann man den Lader anweisen, nur gewisse Kanäle zu laden,
	 * indem man in den Vektor Nullzeiger einfügt. Ist ein Zeiger Null,
	 * so ignoriert der Lader diesen.
	 * 
	 * \param uiLength Anzahl der zu lesenden Samples
	 * \param vpfDest  Vektor mit Zeigern auf die Puffer,
	 *                 in denen die Daten abgelegt werden sollen.
	 *
	 * \note Im Fehlerfall löst die Methode eine Ausnahme des Typs ITAException aus
	 */
	virtual void read(unsigned int uiLength, std::vector<float*> vpfDest)=0;

protected:
	ITAQuantization _eQuantization;
	ITADomain _eDomain;
	unsigned int _uiChannels;
	double _dSamplerate;
	unsigned int _uiLength;
	unsigned int _uiCursor;
	std::string _sComment;
};

//! Schnüffelfunktion (Nur die Eigenschaften einer Audiodatei ermitteln)
ITA_BASE_API void sneakAudiofile(std::string sFilename, ITAAudiofileProperties& props);

//! Audiodatei in Puffer laden (Puffer werden erzeugt)
ITA_BASE_API std::vector<float*> readAudiofile(std::string sFilename, ITAAudiofileProperties& props);

//! Audiodatei in Puffer laden (Puffer sind vorgegeben)
ITA_BASE_API void readAudiofile(std::string sFilename, ITAAudiofileProperties& props, std::vector<float*>& vpfData);

#endif // INCLUDE_WATHER_ITA_AUDIOFILE_READER
