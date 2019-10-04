/*
 * ----------------------------------------------------------------
 *
 *		ITA core libs
 *		(c) Copyright Institute of Technical Acoustics (ITA)
 *		RWTH Aachen University, Germany, 2015-2019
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

#ifndef IW_ITA_THIRD_OCTAVE_FILTER_GENERATOR
#define IW_ITA_THIRD_OCTAVE_FILTER_GENERATOR

#include <ITADSPDefinitions.h>

#include <ITAThirdOctaveMagnitudeSpectrum.h>
#include <ITAFFT.h>
#include <ITAStopWatch.h>

#include <string.h>
#include <vector>

/**
 * Diese Klasse erzeugt FIR-Filter (Impulsantworten) aus Terzband-Betragsspektren.
 * Hierzu wird ein linear-phasiges FIR-Filter mittels Spline-Interpolation erzeugt.
 * Die Filter erzeugen eine Latenz der halben Filterlänge.
 */
class ITA_DSP_API CITAThirdOctaveFIRFilterGenerator
{
public:
	// Design methods
	enum
	{
		LINEAR_PHASE = 0,
		MINIMUM_PHASE
	};

	// Konstruktor
	CITAThirdOctaveFIRFilterGenerator( const double dSampleRate, const int iFilterLength );

	// Destruktor
	~CITAThirdOctaveFIRFilterGenerator();

	// Filterlänge zurückgeben [Samples]
	int GetFilterLength() const;

	//! Returns sampling rate [Samples/s]
	double GetSampleRate() const;

	// Latenz in den Filtern zurückgeben [Samples]
	int GetLatency() const;

	// Mittlere Laufzeit der Erzeuger-Methode zurückgeben
	double GetAverageRuntime() const;

	// Dateiname für Debug-Ausgaben setzen
	void SetDumpFilename( const std::string& sFilename );

	// Filter erzeugen
	void GenerateFilter( const ITABase::CThirdOctaveGainMagnitudeSpectrum& oTOMagnitudes, float* pfFilterCoeffs, bool bMinimumPhase = false);

private:
	double m_dSamplerate;		// Abtastrate der Ausgabefilter [Hz]
	int m_iFilterLength;		// Länge der Ausgabefilter
	int m_iDFTCoeffs;			// Anzahl symetrischer DFT-Koeffizienten
	float m_fDeltaF;			// DFT-Frequenzauflösung [Hz]
	int m_iInputFreqs;			// Anzahl Frequenzstützstellen für Interpolation (31 Terzen + 2 Ränder)
	float* m_pfInputFreqs;		// Frequenzstützstellen der Eingabedaten (Terzen) @todo jst: std::vector
	float* m_pfInputData;		// Zwischenspeicher für die Interpolation @todo jst: std::vector
	float* m_ypp;				// Interpolationsdaten
	float* m_pfBuf1;
	float* m_pfBuf2;
	bool m_bWindow;				// Apply window?
	float* m_pfWindow;
	ITAFFT m_ifft;
	std::string m_sDumpFilename;

	mutable ITAStopWatch m_sw;
};

#endif // IW_ITA_THIRD_OCTAVE_FILTER_GENERATOR
