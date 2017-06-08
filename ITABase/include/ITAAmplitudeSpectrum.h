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

#ifndef INCLUDE_WATCHER_ITA_AMPLITUDE_SPECTRUM
#define INCLUDE_WATCHER_ITA_AMPLITUDE_SPECTRUM

#include <ITABaseDefinitions.h>
#include <ITASpectrum.h>


//! Amplitude spectrum of arbitrary size and base frequencies
/**
  * Class for amplitude spectra, that is intended to be used with linear values (gains).
  *
  * Will raise CITAException on errors.
  *
  * @sa CITAMAgnitudeSpectrum, CITAPhaseSpectrum, CITAHDFTSpectrum
  *
  */
class ITA_BASE_API CITAAmplitudeSpectrum : public CITASpectrum
{
public:
	CITAAmplitudeSpectrum( const int nNumBands );
	virtual inline ~CITAAmplitudeSpectrum() {};
	
	std::vector< float > GetAmplitudesCopy() const;
	const std::vector< float >& GetAmplitudes() const;

	void SetAmplitudes( const std::vector< float >& vfAmplitudes );
	void SetAmplitude( const int iFrequencyBandIndex, const float fAmplitudeValue );

	void SetIdentity();
	void SetZero();
	bool IsIdentity() const;
	bool IsZero() const;
		
	bool CompareEqualValues( const CITAAmplitudeSpectrum& oOtherSpectrum, const float fThreshold = 10.0e-10 ) const;
};

#endif // INCLUDE_WATCHER_ITA_AMPLITUDE_SPECTRUM
