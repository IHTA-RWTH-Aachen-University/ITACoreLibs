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

#ifndef INCLUDE_WATCHER_ITA_THIRD_OCTAVE_MAGNITUDE_SPECTRUM
#define INCLUDE_WATCHER_ITA_THIRD_OCTAVE_MAGNITUDE_SPECTRUM

#include <ITABaseDefinitions.h>
#include <ITAMagnitudeSpectrum.h>


//! Third octave Magnitude spectrum
/**
  * Class for third octave magnitude spectra with predefined center frequencies.
  *
  * Will raise CITAException on errors.
  *
  * @sa 
  *
  */
class ITA_BASE_API CITAThirdOctaveMagnitudeSpectrum : public CITAMagnitudeSpectrum
{
public:
	inline CITAThirdOctaveMagnitudeSpectrum()
		: CITAMagnitudeSpectrum( 10 )
	{
		m_vfCenterFrequencies = { 31.5f, 63, 125, 250, 500, 1000, 2000, 4000, 8000, 16000 };
	};

	virtual inline ~CITAThirdOctaveMagnitudeSpectrum() {};

protected:
	void SetCenterFrequencies( const std::vector<float>& vfCenterFrequencies );
};

#endif // INCLUDE_WATCHER_ITA_THIRD_OCTAVE_MAGNITUDE_SPECTRUM
