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

#ifndef INCLUDE_WATCHER_ITA_FINITE_IMPULSE_RESPONSE
#define INCLUDE_WATCHER_ITA_FINITE_IMPULSE_RESPONSE

// ITABase
#include <ITABaseDefinitions.h>
#include <ITASampleBuffer.h>

#include <string>

//! Single channel finite impulse response class / FIR filter
/**
  * ITASampleBuffer with a sampling rate = finite impulse response.
  * For multi channel FIR filter, @sa ITAMultichannelFiniteImpulseResponse
  */
class ITA_BASE_API CITAFiniteImpulseResponse : public ITASampleBuffer
{
public:
	//! Create empty FIR filter
	/**
	  * Requires initialization to be used, otherwise methods will throw ITAException.
	  */
	CITAFiniteImpulseResponse();

	//! Create FIR filter of certain size with given sampling frequency
	/**
	  * \param iLength	Length (size) of buffer in samples
	  */
	explicit CITAFiniteImpulseResponse( const int iLength, const double dSampleRate, const bool bZeroInit = true );

	//! Copy constructor as pointer
	/**
	 * \param pSource Pointer to source buffer
	 */
	CITAFiniteImpulseResponse( const CITAFiniteImpulseResponse* pSource );

	//! Copy constructor as reference
	/**
	  * \param pbSource Reference to source buffer
	  */
	CITAFiniteImpulseResponse( const CITAFiniteImpulseResponse& sbSource );

	virtual inline ~CITAFiniteImpulseResponse() {};

	//! Sampling frequency of FIR filter (double of Nyquist frequency)
	double GetSampleRate() const;

	//! Nyquist frequency of FIR filter (half of sample rate)
	double GetNyquistFrequency() const;

	//! Initialize
	/**
	  * (Re-)Initialize a sample buffer
	  *
	  * @param[in] iLength	   Number of new samples
	  * @param[in] dSampleRate Sampling rate of FIR filter (double of Nyquist frequency)
	  * @param[in] bZeroInit	   Init with zeros
	  */
	void Init( const int iLength, const double dSampleRate, const bool bZeroInit = true );


private:
	//! Disable this Init method from sample buffer
	void Init( int, bool );

	double m_dSampleRate; //!< Sampling rate
};

#endif // INCLUDE_WATCHER_ITA_FINITE_IMPULSE_RESPONSE
