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

#ifndef IW_ITA_IIR_FILTER_ENGINE
#define IW_ITA_IIR_FILTER_ENGINE

#include <ITADSPDefinitions.h>
#include <vector>

//! Implements digital biquad component for IIR filtering
/**
  * @todo jst: translate comments to English.
  *
  * Diese Klasse realisiert ein Biquad IIR Filter. Es hat einen globalen Verstärkungsfaktor (Gain),
  * damit eine Kaskadierung vieler Biquads zur Bandfilterung benutzt werden kann.
  * Die Umsetzung erfolgt in Kanonischer Form, um möglichst wenig Multiplizierer/Addierer und
  * Verzögerer zu benutzen.
  */
class ITA_DSP_API CITAIIRFilterEngine
{
public:
	
	CITAIIRFilterEngine( unsigned int iOrder );

	virtual inline ~CITAIIRFilterEngine() {};

	//! Clears all accumulators
	void ClearAccumulators();

	void Reset();

	void SetParametersToZero();
	void SetParametersToIdentity();
	void SetParameters( const std::vector< float >& vfNominator, const std::vector< float >& vfDenominator );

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
	

private:
	std::vector< float > m_vfNumerator; //!< Nominators
	std::vector< float > m_vfDenominator; //!< Denominators
	std::vector< float > m_vfAccumulator; //!< Accumulators
};

#endif // IW_ITA_IIR_FILTER_ENGINE
