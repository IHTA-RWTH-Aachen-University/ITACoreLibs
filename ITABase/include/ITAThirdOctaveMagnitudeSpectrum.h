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


//! Third octave magnitude spectrum
/**
  * Class for third octave magnitude spectra with predefined center frequencies.
  *
  * Will raise CITAException on errors.
  *
  * @sa CITAWholeOctaveMagnitudeSpectrum
  */
class CITAThirdOctaveMagnitudeSpectrum : public CITAMagnitudeSpectrum
{
public:
	inline CITAThirdOctaveMagnitudeSpectrum()
		: CITAMagnitudeSpectrum( GetNumBands() )
	{
		m_vfCenterFrequencies = GetCenterFrequencies();
	};

	inline static int GetNumBands()
	{
		return 31;
	};

	inline static std::vector< float > GetCenterFrequencies()
	{
		return 
		{
			20, 25, 31.5f, 40, 50, 63, 80, 100, 125, 160, 200,
				250, 315, 400, 500, 630, 800, 1000, 1250, 1600, 2000,
				2500, 3150, 4000, 5000, 6300, 8000, 10000, 12500, 16000, 20000
		};
	};

	virtual inline ~CITAThirdOctaveMagnitudeSpectrum() {};

	virtual inline bool CompareEqualValues( const CITAThirdOctaveMagnitudeSpectrum& oOtherSpectrum, const float fThreshold = 10.0e-10 )
	{
		return CITASpectrum::CompareEqualValues( oOtherSpectrum, fThreshold );
	};

protected:
	void SetCenterFrequencies( const std::vector<float>& vfCenterFrequencies );
};

#endif // INCLUDE_WATCHER_ITA_THIRD_OCTAVE_MAGNITUDE_SPECTRUM
