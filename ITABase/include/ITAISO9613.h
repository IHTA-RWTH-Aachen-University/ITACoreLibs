/*
 * ----------------------------------------------------------------
 *
 *		ITA core libs
 *		(c) Copyright Institute of Technical Acoustics (ITA)
 *		RWTH Aachen University, Germany, 2015-2018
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

#ifndef INCLUDE_WATCHER_ITA_ISO_9613
#define INCLUDE_WATCHER_ITA_ISO_9613

// ITABase
#include <ITABaseDefinitions.h>
#include <ITAThirdOctaveMagnitudeSpectrum.h>

#include <string>

namespace ITABase
{
	namespace ISO9613
	{
		//! Calculates the atmospheric absorption after ISO 9613-1 for one frequency in decibels
		/**
		  * Standard: ISO 9613-1:1993
		  *
		  * \param dFrequency Base frequency [Hz]
		  * \param fDistance Distance [m]
		  * \param fTemperature Temperature [°C]
		  * \param fStaticPressure Static air pressure [Pa]
		  * \param fHumidity Relative humidity [%]
		  *
		  * @return Atmospheric absorption in dB
		  */
		double AtmosphericAbsorption( double dFrequency, double dDistance, double dTemperature, double dStaticPressure, double dHumidity );

		//! Calculates the atmospheric absorption after ISO 9613-1: A_{atm} (formula 8) in decibels
		/**
		  * Standard: ISO 9613-1:1993
		  *
		  * \param oA_atm_dB Third-octave magnitude spectrum with atmospheric attenuation values in decibel
		  * \param fDistance Distance [m]
		  * \param fTemperature Temperature [°C]
		  * \param fStaticPressure Static air pressure [Pa]
		  * \param fHumidity Relative humidity [%]
		  */
		void AtmosphericAbsorption( ITABase::CThirdOctaveDecibelMagnitudeSpectrum& oA_atm_dB, double dDistance, double dTemperature, double dStaticPressure, double dHumidity );

		//! Calculates the atmospheric absorption in linear factors (instead of decibels)
		void AtmosphericAbsorption( ITABase::CThirdOctaveFactorMagnitudeSpectrum& oA_atm_factor, double dDistance, double dTemperature, double dStaticPressure, double dHumidity );

	}
}

#endif // INCLUDE_WATCHER_ITA_ISO_9613
