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

	//! Output write modes
	enum
	{
		OUTPUT_OVERWRITE = 0, //!< Overwrites output
		OUTPUT_ADD = 1		  //!< Adds to the output
	};

	CITABiquad();

	virtual inline ~CITABiquad() {};

	//! Clears all accumulators
	void Clear();

	//! Filter samples, simple variant without any gain (factor)
	/**
	  * Direct second canonical form.
	  *
	  * @param[in] pfInputData Input samples
	  * @param[out] pfOutputData Output samples
	  * @param[in] iNumSamples Number of samples to be processed
	  *
	  * @note Input and output samples must have same length
	  */
	void Process( const float* pfInputData, float* pfOutputData, const int iNumSamples );
	
	//! Filter samples, simple variant with given gain (factor)
	/**
	  * Direct second canonical form.
	  *
	  * @param[in] pfInputData Input samples
	  * @param[out] pfOutputData Output samples
	  * @param[in] iNumSamples Number of samples to be processed
	  * @param[in] fOutputGain Gain (factor) for output
	  * @param[in] iOutputMode Add to or overwrite output buffer
	  *
	  * @note Input and output samples must have same length
	  */
	void Process( const float* pfInputData, float* pfOutputData, const int iNumSamples, const float fOutputGain, const int iOutputMode );
	
	
	//! Filter samples, simple variant with given gain (factor)
	/**
	  * Direct second canonical form.
	  *
	  * @param[in] pfInputData Input samples
	  * @param[out] pfOutputData Output samples
	  * @param[in] iNumSamples Number of samples to be processed
	  * @param[in] fOutputGain1 Initial gain (factor) for output
	  * @param[in] fOutputGain2 Target gain (factor) for output
	  * @param[in] iOutputMode Add to or overwrite output buffer
	  *
	  * @note Input and output samples must have same length
	  */
	void Process( const float* pfInputData, float* pfOutputData, const int iNumSamples, const float fOutputGain1, const float fOutputGain2, const int iOutputMode );

private:
	float vfAccumulators[ 2 ]; //!< Accumulators
};

#endif // IW_ITA_BIQUAD
