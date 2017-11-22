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

#ifndef IW_ITA_FILTERBANK_IIR
#define IW_ITA_FILTERBANK_IIR

#include <ITADSPDefinitions.h>

class CITAFilterbankIIRImpl;

//! Implements IIR filter bank
/**
  * Uses filtering structures with loop back paths.
  */
class ITA_DSP_API CITAFilterbankIIR
{
public:
	virtual inline ~CITAFilterbankIIR() {};

	//! Factory method
	/**
	  * @param[in] iBlockLength Processing block length
	  * @param[in] dSampleRate Processing sampling rate
	  */
	static CITAFilterbankIIR* Create( const int iBlockLength, const double dSampleRate );

	//! Filter samples, simple variant without any gain (factor)
	/**
	  *
	  * @param[in] pfInputData Input samples
	  * @param[out] pfOutputData Output samples
	  * @param[in] iNumSamples Number of samples to be processed
	  *
	  * @note Input and output samples must have same length
	  */
	virtual void Process( const float* pfInputData, float* pfOutputData ) = 0;
	
private:
	CITAFilterbankIIRImpl* m_pImpl; //!< DSP filter instance
};

#endif // IW_ITA_FILTERBANK_IIR
