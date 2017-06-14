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

#ifndef INCLUDE_WATCHER_ITA_AUDIO_SAMPLE
#define INCLUDE_WATCHER_ITA_AUDIO_SAMPLE

// ITABase
#include <ITABaseDefinitions.h>
#include <ITASampleFrame.h>

#include <string>

//! Multi-channel audio sample with floating point quantization
/**
  * ITASampleFrame with a sampling rate. Also converts from other sampling rates.
  */
class ITA_BASE_API CITAAudioSample : public ITASampleFrame
{
public:
	//! Create empty audio sample
	/**
	  * Requires initialization or load to be used, otherwise methods will throw ITAException.
	  */
	CITAAudioSample( const float fSampleRate = 44100.0f );
	
	//! Create audio sample from file
	/**
	  * Requires initialization or load to be used, otherwise methods will throw ITAException.
	  */
	CITAAudioSample( const std::string& sFilePath );

	//! Create (empty) audio sample with given parameters
	/**
	  * @param[in] iNumChannels	   Number of channels
	  * @param[in] iLengthSamples	   Number of new samples
	  * @param[in] fSampleRate Sampling rate of audio sample
	  * @param[in] bZeroInit	   Init with zeros
	  */
	explicit CITAAudioSample( const int iChannels, const int iLength, const float fSampleRate, const bool bZeroInit = true );

	//! Copy constructor as pointer
	/**
	 * \param pSource Pointer to source audio sample
	 */
	CITAAudioSample( const CITAAudioSample* pSource );

	//! Copy constructor as reference
	/**
	  * \param pbSource Reference to source audio sample
	  */
	CITAAudioSample( const CITAAudioSample& sbSource );

	virtual inline ~CITAAudioSample() {};

	//! Sampling frequency of audio sample
	float GetSampleRate() const;
	
	//! Initialize
	/**
	  * (Re-)Initialize an audio sample
	  *
	  * @param[in] iNumChannels	   Number of channels
	  * @param[in] iLengthSamples	   Number of new samples
	  * @param[in] fSampleRate Sampling rate of audio sample
	  * @param[in] bZeroInit	   Init with zeros
	  */
	void Init( const int iNumChannels, const int iLengthSamples, const float fSampleRate, const bool bZeroInit = true );

	//! Read from sample buffer with sample rate conversion
	void Load( const ITASampleFrame& sfSource, const float fSourceSampleRate );

	//! Read from other audio sample with sample rate conversion
	void Load( const CITAAudioSample& oSource );

	//! Load audio sample from file and inherit it's sample rate
	void Load( const std::string& sFilePath );

	//! Load audio sample from file and convert sample rate, if necessary
	void LoadWithSampleRateConversion( const std::string& sFilePath );

	//! Load audio sample from file and convert sample rate, if necessary
	void LoadWithSampleRateConversion( const CITAAudioSample& asSource );

private:

	//! Disable this Init method from sample buffer
	void Init( int, int, bool );

	//! Disable load without sample rate
	void Load( const std::string&, const double& );

	float m_fSampleRate; //!< Sampling rate
};

#endif // INCLUDE_WATCHER_ITA_AUDIO_SAMPLE
