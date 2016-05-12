/*
* ----------------------------------------------------------------
*
*		ITA core libs
*		(c) Copyright Institute of Technical Acoustics (ITA)
*		RWTH Aachen University, Germany, 2015-2016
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
// $Id: ITAHDFTSpectra.h 2727 2012-06-26 13:15:00Z stienen $

#ifndef INCLUDE_WATCHER_ITA_HDFT_SPECTRUM
#define INCLUDE_WATCHER_ITA_HDFT_SPECTRUM

// ITA includes
#include <ITACTCDefinitions.h>
#include <ITAException.h>

// STL includes
#include <vector>

class ITAHDFTSpectrum;

//! Multi-channel half-sided discrete fourier spectra
/**
  *
  * This class describes DFT spectrum data with variable number channels
  * and provides functionality for manipulation and math operations.
  *
  * This class extends the \ITAHDFTSpectrum for multi-channel applications.
  *
  */
class ITA_CTC_API ITAHDFTSpectra
{
public:

	//! Constructor that initializes the
	ITAHDFTSpectra( const double dSampleRate, const int iNumChannels, const int iDFTSize, const bool bZeroInit=true );

	//! Constructor that uses a non-empty HDFTSpectrum vector
	ITAHDFTSpectra( const std::vector< ITAHDFTSpectrum* >& vpSpectrumVec );

	//! Standard destructor
	~ITAHDFTSpectra();

	//! Return number of channels
	/**
	  * \return Number of spectra / dimension of filter
	  */
	int GetNumChannels() const;

	//! Return DFT size
	/**
	  * \return Number of coeffs + 1 for DC value
	  */
	int GetDFTSize() const;

	//! Return sampling rate
	double GetSampleRate() const;

	//! Adds the given spectra channel-wise
	void add( const ITAHDFTSpectra* );

	//! Subtracts the given spectra channel-wise
	void sub( const ITAHDFTSpectra* );

	//! Multiplies the given spectra channel-wise
	void mul( const ITAHDFTSpectra* );

	//! Multiplies the conjugate of the given spectra without data copy channel-wise
	void mul_conj( const ITAHDFTSpectra* );

	//! Multiplies a scalar
	void mul_scalar( double );

	//! Divides the given spectra channel-wise
	void div( const ITAHDFTSpectra* );

	//! Set unity (all coefficiants real one)
	void SetUnity();

	//! Set unity (all coefficiants real one)
	void SetZero();

	//! Copy from another Spectra
	void CopyFrom(const ITAHDFTSpectra* otherSpectra);

	//! Subscript operator gives direct access to spectrum channel
	const ITAHDFTSpectrum* operator[]( const int ) const;
	ITAHDFTSpectrum* operator[]( const int );

	//! Export to hard drive
	/**
	  * This function exports the data to hard drive
	  * by converting to time domain and saving a 
	  * multi-channel WAV file.
	  *
	  * \param sFilePath Path to the taget file (auto-adds '.wav' if no suffix given)
	  * \param bNormalize normalizes using max peak in all channels (perserving relative difference between channels)
	  */
	void Export( const std::string& sFilePath, bool bNormalize = false ) const;

private:
	//! Standard constructor
	ITAHDFTSpectra();

	std::vector< ITAHDFTSpectrum* > m_vpSpectra; //! DFT spectra
};

#endif // INCLUDE_WATCHER_ITA_HDFT_SPECTRUM