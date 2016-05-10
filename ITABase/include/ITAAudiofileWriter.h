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
// $Id: ITAAudiofileWriter.h,v 1.5 2010-02-22 09:53:46 schluetter Exp $

#ifndef INCLUDE_WATHER_ITA_AUDIOFILE_WRITER
#define INCLUDE_WATHER_ITA_AUDIOFILE_WRITER

#include <ITABaseDefinitions.h>
#include <ITAAudiofileCommon.h>

// Includes der Standard Template Library (STL)
#include <string>
#include <vector>

// Vorwärtsdeklarationen
class ITASampleBuffer;
class ITASampleFrame;

/**
 * Abstrakte Klasse welche allgemeine Schreiber für Audiodateien realisiert
 */
class ITA_BASE_API ITAAudiofileWriter
{
public:
	//! Factory-Method (Lader erzeugen)
	/**
	 * \note Das Feld uiLength in props wird ignoriert!
	 * \note Gibt niemals NULL zurück. Löst aber ggf. eine ITAException aus
	 */
	static ITAAudiofileWriter* create(std::string sFilename,
		                              const ITAAudiofileProperties& props);

	//! Destruktor
	virtual ~ITAAudiofileWriter();

	//! Schreiben
	/**
	 * Schreibt uiLength Samples aus den im �bergebenen Vektor enthaltenen
	 * Float-Puffern in die Audiodatei. Die Anzahl der Float-Puffer ist muss
	 * <b>nicht</b> gleich der Anzahl der Kan�le der Audiodatei sein,
	 * darf diese Anzahl aber nicht �berschreiten.
	 * Enth�lt der �bergebene Vektor weniger Zeiger als die Audiodatei
	 * Kan�le hat, werden nur die ersten Kan�le geschrieben. Alle weiteren
	 * Kan�le werden mit Nullsamples belegt.
	 * Ferner kann man den Schreiber anweisen, nur gewisse Kan�le zu schreiben,
	 * indem man in den Vektor Nullzeiger einf�gt. Ist ein Zeiger Null,
	 * so ignoriert der Schreiber diesen und belegt den korrespondierenden
	 * Kanal mit Nullsamples.
	 * 
	 * \param uiLength   Anzahl der zu lesenden Samples
	 * \param vpfSource  Vektor mit Zeigern auf die Puffer,
	 *                   aus denen die Daten gelesen werden sollen.
	 *
	 * \note Im Fehlerfall l�st die Methode eine Ausnahme des Typs ITAException aus
	 */
	virtual void write(unsigned int uiLength, std::vector<const float*> vpfSource)=0;

	//! Schreiben
	/**
	 * Variante ohne const-Pointer.
	 */
	virtual void write(unsigned int uiLength, std::vector<float*> vpfSource);

	//! Schreiben (SampleFrame)
	/**
	 * Diese Variante schreibt einen kompletten SampleFrame in die Datei
	 */
	virtual void write(const ITASampleFrame* psfSource);

	//! Schreiben (SampleFrame)
	/**
	 * Diese Variante schreibt einen SampleFrame in die Datei, wobei
	 * die Anzahl Samples und der Startoffset im Frame gesetzt werden können.
	 */
	virtual void write(const ITASampleFrame* psfSource, int iNumSamples, int iOffset=0);
};

//! Inhalte von Puffer in Audiodatei schreiben
/**
 * \note Hier muss die L�nge in props explizit angegeben werden!
 */
ITA_BASE_API void writeAudiofile(std::string sFilename, const ITAAudiofileProperties& props, std::vector<const float*>& vpfSource);
ITA_BASE_API void writeAudiofile(std::string sFilename, const ITAAudiofileProperties& props, std::vector<float*>& vpfSource);

//! Mono-Zeitsignal in Audiodatei schreiben
ITA_BASE_API void writeAudiofile(std::string sFilename, const float* pfData, unsigned int uiLength, double dSamplerate, ITAQuantization eQuantization=ITA_INT16);

//! Stereo-Zeitsignal in Audiodatei schreiben
ITA_BASE_API void writeAudiofile(std::string sFilename, const float* pfDataCh0, const float* pfDataCh1, unsigned int uiLength, double dSamplerate, ITAQuantization eQuantization=ITA_INT16);

//! Inhalt eines Samplebuffer in Audiodatei schreiben
ITA_BASE_API void writeAudiofile(std::string sFilename, const ITASampleBuffer* psbData, double dSamplerate, ITAQuantization eQuantization=ITA_INT16);

//! Inhalt eines Sampleframe in Audiodatei schreiben
ITA_BASE_API void writeAudiofile(std::string sFilename, const ITASampleFrame* psfData, double dSamplerate, ITAQuantization eQuantization=ITA_INT16);

//! Inhalt eines Sampleframe in Audiodatei schreiben (mit SampleRate von SampleFrame)
//ITA_BASE_API void writeAudiofile(std::string sFilename, const ITASampleFrame* psfData, ITAQuantization eQuantization=ITA_INT16);

#endif // INCLUDE_WATHER_ITA_AUDIOFILE_WRITER
