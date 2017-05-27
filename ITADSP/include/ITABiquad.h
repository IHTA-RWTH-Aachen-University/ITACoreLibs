/*
 * ----------------------------------------------------------------
 *
 *		ITA core libs
 *		(c) Copyright Institute of Technical Acoustics (ITA)
 *		RWTH Aachen University, Germany, 2015-2017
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

#ifndef IW_ITA_BIQUAD
#define IW_ITA_BIQUAD

#include <ITADSPDefinitions.h>

//! Implements digital biquad component for IIR filtering
/**
  * @todo jst: translate comments to English.
  *
  * Diese Klasse realisiert ein Biquad IIR Filter. Es hat einen globalen Verstärkungsfaktor (Gain),
  * damit eine Kaskadierung vieler Biquads zur Bandfilterung benutzt werden kann.
  * Die Umsetzung erfolgt in Kanonischer Form, um möglichst wenig Multiplizierer/Addierer und
  * Verzögerer zu benutzen.
  */
class ITA_DSP_API CITABiquad
{
public:
	// [stienen] Atomic? Lock? ... cpp Datei?

	class ITA_DSP_API CParams
	{
	public:
		float g;  //!< Verstärkungsfaktor (Gain)
		float a1; //!< Nenner-Koeffizient 1
		float a2; //!< Nenner-Koeffizient 2
		float b0; //!< Zähler-Koeffizient 0
		float b1; //!< Zähler-Koeffizient 1
		float b2; //!< Zähler-Koeffizient 2

		CParams();

		//! Parameter setzen
		/**
		* \param params Filterparameter/Koeffizienten, Reihenfolge: g, b0, b1, b2, a1, a2
		*
		* \note Reihenfolge der Parameter beachten
		*/
		void SetParameters( const float params[] );

	} oParams;

	//! Überblendmodus der Ausgabe
	enum
	{
		OUTPUT_OVERWRITE = 0, //!< Ausgabe überschreiben
		OUTPUT_ADD = 1		  //!< Ausgabe addieren
	} OutputFadeMode;

	//! Standardkonstruktor
	/**
	  * Setzt interne Werte und Koeffizienten für
	  * einen idealen Übertrager
	  */
	CITABiquad();

	//! Destruktor
	virtual inline ~CITABiquad() {};

	//! Löscht alle internen Puffer
	/**
	  * Setzt Akkumulatoren auf 0.
	  */
	void Clear();

	//! Filtert Samples, einfache Variante ohne Verstärkungsfaktoren
	/**
	  * Filtert samples gemäß der Direkten Form 2 (Kanonische Form)
	  *
	  * \param in Eingabesamples
	  * \param in Ausgabesamples
	  * \param in Anzahl der Eingabe- und Ausgabesamples
	  *
	  * \note Eingabe- und Ausgabepuffer dürfen gleich sein
	  */
	void Process( const float* pfInputData, float* pfOutputData, const int iNumSamples );

	//! Filtert Samples, Variante mit Überlenden zu einer vorgegebenen Ausgabeverstärkung
	/**
	  * \param in Eingabesamples
	  * \param out Ausgabesamples
	  * \param nsamples Anzahl der Eingabe- und Ausgabesamples
	  * \param outputGain Ausgabeverstärkung Ausgangsparameter
	  * \param outputMode Überblendmodus, eines aus #OutputFadeMode
	  *
	  * \note Verändern nicht den internen Verstärkungsfaktor #g (Gain)
	  * \note Eingabe- und Ausgabepuffer dürfen gleich sein
	  */
	void Process( const float* pfInputData, float* pfOutputData, const int iNumSamples, const float fOutputGain, const int iOutputMode );

	//! Filtert Samples. Fette Variante (Ausgabemodus, Überblendung der Gains)
	/**
	  * Filtert Samples und setzt gleichzeitig eine Verstärkungsänderung um.
	  * Interpoliert lineare zwischen Gain1 und Gain2 auf allen Samples.
	  *
	  * \param in Eingabesamples
	  * \param out Ausgabesamples
	  * \param nsamples Anzahl der Eingabe- und Ausgabesamples
	  * \param outputGain1 Ausgabeverstärkung Ausgangsparameter
	  * \param outputGain2 Ausgabeverstärkung Zielparameter
	  * \param outputMode Überblendmodus, eines aus #OutputFadeMode
	  *
	  * \note Verändern nicht den internen Verstärkungsfaktor #g (Gain)
	  * \note Eingabe- und Ausgabepuffer dürfen gleich sein
	  */
	void Process( const float* pfInputData, float* pfOutputData, const int iNumSamples, const float fOutputGain1, const float fOutputGain2, const int iOutputMode );

private:
	float z[ 2 ]; //!< Accumulators
};

#endif // IW_ITA_BIQUAD
