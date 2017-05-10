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

#ifndef INCLUDE_WATCHER_ITA_MAGNITUDE_SPECTRUM
#define INCLUDE_WATCHER_ITA_MAGNITUDE_SPECTRUM

#include <ITABaseDefinitions.h>
#include <ITASpectrum.h>


//! Magnitude spectrum of arbitrary size and base frequencies
/**
  * Class for magnitude spectra, that is intended to be used with decibel values (magnitudes).
  *
  * Will raise CITAException on errors.
  *
  * @sa CITAAmplitudeSpectrum, CITAPhaseSpectrum, CITAHDFTSpectrum
  *
  */
class ITA_BASE_API CITAMagnitudeSpectrum : public CITASpectrum
{
public:
	CITAMagnitudeSpectrum( const int nNumBands );
	virtual inline ~CITAMagnitudeSpectrum() {};
	
	std::vector< float > GetMagnitudesCopy() const;
	const std::vector< float >& GetMagnitudes() const;
	const std::vector< float >& GetFrequencies() const;

	void SetMagnitudes( const std::vector< float >& vfMagnitudes );
	void SetMagnitude( const int iFrequencyBandIndex, const float fMagnitudeValue );

	void SetIdentity();
	void SetZero();
	bool IsIdentity() const;
	bool IsZero() const;
		
	bool CompareEqualValues( const CITAMagnitudeSpectrum& oOtherSpectrum, const float fThreshold = 10.0e-10 ) const;
};

#endif // INCLUDE_WATCHER_ITA_MAGNITUDE_SPECTRUM
