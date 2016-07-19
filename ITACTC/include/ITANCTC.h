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
// $Id: ITANCTC.h 2395 2012-04-20 06:58:52Z stienen $

#ifndef INCLUDE_WATCHER_ITA_N_CTC
#define INCLUDE_WATCHER_ITA_N_CTC

#include <ITACTCDefinitions.h>

#include <string>
#include <vector>

#include <ITAAtomicPrimitives.h>
#include <ITAFFT.h>
#include <ITASampleFrame.h>
#include <ITAStopwatch.h>
#include <ITAHDFTSpectra.h>

#include <VistaBase/VistaVector3D.h>
#include <VistaMath/VistaGeometries.h>
//#include <VistaBase/VistaQuaternion.h>

class ITANCTCStreamFilter;
class DAFFContentIR;
class DAFFContentDFT;
class ITADatasource;

//! ITANCTC - Crosstalk-Cancellation framework
/**
  *
  * See dissertation of Bruno Masiero
  *
  * non-reentrant
  *
  * Crosstalk-Cancellation-Engine for arbitrary loudspeaker
  *					configurations using pseudo-inverse matrix solution with
  *					all channels active
  * 
  */
class ITA_CTC_API ITANCTC
{
public:

	//! CTC filter algorithms
	enum CTCFilterAlgorithms
	{
		CTC_REGULARIZED = 0, //!< Regularized algorithm
		CTC_WIENER_REG,		 //!< Regularized Wiener algorithm
		CTC_WIENER_REG_MIN,	 //!< Regularized Wiener algorithm with minimum phase filter
	};

	//! Data class that encapsules the pose of an object
	/**
	  * The pose of an object such as a loudspeaker or head
	  * stores the position as well as orientation. While
	  * view and up vectors are used to determine the orientation
	  * of the object, they can also be set in yaw, pitch and
	  * roll convention.
	  */
	class ITA_CTC_API Pose
	{
	public:
		inline Pose() {};

		VistaVector3D vPos;			//!< Position vector
		//VistaQuaternion qOrient;	//!< Orientation
		VistaVector3D vView;		//!< View direction (OpenGL convention)
		VistaVector3D vUp;			//!< Up direction (OpenGL convention)

		Pose& operator=( const Pose& );

		//! Set the orientation using yaw-pitch-roll (YPR) convention [degrees]
		/**
		  * \note All angles in degrees [°]
		  */
		void SetOrientationYPRdeg( double fYaw, double fPitch, double fRoll );

		//! Get YPR angles
		void GetOrientationYPRdeg( float& fYaw, float& fPitch, float& fRoll ) const;
	};


	//! Data class that describes a single wall
	/**
	  * A Wall is described by four vertices (VistaVector3D), one for each
	  * corner of the wall and a VistaPlane.  
	  */
	class ITA_CTC_API Wall
	{
	public:
		Wall(const int ivertind1,const int ivertind2,const int ivertind3,const int ivertind4,const VistaVector3D& voNormVector, const std::vector<VistaVector3D*>& voCaveVertices);
		~Wall();
		bool calculateIntersection(const VistaRay& ray, VistaVector3D& intersectionPoint);
		//VistaPlane m_oWallPlane;
		VistaVector3D m_norm;
		std::vector<VistaVector3D*> m_voCornerVertices;
	};


	//! NCTC configuration data class
	/**
	  * This static configuration data has to be passed
	  * for each instance if the CircularNCTC class. Changes
	  * cannot be made afterwards.
	  * For dynamic parameters like Beta oder Delay have a look at
	  * the corresponding setters/getters
	  *
	  */
	class ITA_CTC_API Config
	{
	public:

		enum
		{
			OPTIMIZATION_NONE = 0,					//!< No optimization
			OPTIMIZATION_AIXCAVE_FULLY_CLOSED,		//!< aixCAVE early reflection compensation (closed door)
			OPTIMIZATION_AIXCAVE_PARTIALLY_OPEN,	//!< aixCAVE early reflection compensation (partially opened door)
			OPTIMIZATION_AIXCAVE_OPEN,				//!< aixCAVE early reflection compensation (opened door)
		};

		int N;					//!< Number of loudspeakers
		int iCTCFilterLength;	//!< CTC filter taps, i.e. 4096
		double dSampleRate;		//!< Sampling rate
		float fSpeedOfSound;	//!< Speed of sound, m/s
		int iOptimization;		//!< Optimizartion, i.e. aixCAVE early reflection compensation, see optimization enumeration above

		class ITA_CTC_API Loudspeaker
		{
		public:
			Loudspeaker();
			Loudspeaker( const Pose& oStaticPose );
			Pose oPose;							//!< Pose of loudspeaker
			const DAFFContentDFT* pDirectivity;	//!< Directivity data
		};
		std::vector< Loudspeaker > voLoudspeaker; //!< Loudspeaker of this setup

		class ImageSource:public Loudspeaker
		{
		public:
			ImageSource();
			ImageSource(const Pose& oStaticPose, int order);
			ImageSource(int order);
			int m_order; //!< Order of Reflection of this VS
			int m_iReflectedWallIdx; //!< index of wall this VS was reflected on
			const ImageSource* m_oParentVS; //!< pointer to parent VS
		};

	};

	//! Constructor
	/**
	  * Creates the NCTC module for N selected loudspeakers using the poses (position & orientation) 
	  * given by the specified configuration file. The number of loudspeakers is defined 
	  * through the configuration's SelectedSpeakers list. The configuration may have more
	  * loudspeakers defined than are selected in the end.
	  *
	  * \note Throws ITAException errors
	  *
	  * \param oNCTCConfig The configuration, see \Config
	  *
	  */
	ITANCTC( const Config& oNCTCConfig );

	//! Destructor
	~ITANCTC();

	//! Get the number of loudspeaker for this CTC enginge
	/**
	  * \return number of channels (N)
	  *
	  */
	int GetN() const;

	//! Configuration getter
	/**
	  * \return Static configuration parameters
	  */
	const Config& GetConfig() const;

	//! Get beta parameter
	/**
	  * \return Beta parameter
	  */
	float GetBeta();

	//! Set beta parameter
	/**
	  * \param fBeta Set the beta regularization parameter
	  */
	void SetBeta( float fBeta );

	//! Get additional delay parameter
	/**
	  * \return Delay in seconds
	  */
	std::vector< float > GetDelayTime();

	//! Set additional delay parameter in seconds (affects all channels)
	/**
      * The default value is half of the filter length.
      *
      * @note Will overwrite existing individual values.
	  *
	  * @param fDelayTime Set the time delay (all channels)
	  */
	void SetDelayTime( float fDelayTime );

	//! Set delay parameter in seconds for each loudspeaker channel individually
	/**
	  * The CTC filter set for each channel (loudspeaker) will be delayd by given time. This is
	  * helpful to overcome latency issues with different types of loudspeakers.
	  *
      * The default value is half of the filter length.
      *
	  * \param vfDelayTime Set the time delay (each channel/loudspeaker individually)
	  */
	void SetDelayTime( std::vector< float > vfDelayTime );
	
	//! Sets the optimization
	/**
	  * Optimization setter, i.e. early reflection compensation for aixCAVE (see enum of Config)
	  */
	void SetOptimization( int iOptimization );

	//! Optimization getter
	/**
	  * Optimization getter, i.e. early reflection compensation for aixCAVE (see enum of Config)
	  */
	int GetOptimization() const;

	//! Get loudspeaker pose
	/**
	  * \param	iLoudspeakerID Identifier of loudspeaker (begins with 0, max N-1)
	  * \return	Returns the pose of a loudspeaker
	  */

	const Pose& GetLoudspeakerPose( int iLoudspeakerID ) const;

	//! Set HRIR dataset
	/**
	  * \param pHRIRDatabase The DAFF impulse response file with the head-related information
	  *
	  */
	void SetHRIR( const DAFFContentIR* pHRIR );
	
	//! Update the head position and orientation (combination = pose)
	/**
	  * Use this method to update the head pose (position and/or orientation). This is
	  * usually data that your tracking device provides. The CircularNCTC will then update
	  * for the new sweet spot.
	  *
	  * \param oHead	Pose of head (from tracking device)
	  */
	void UpdateHeadPose( const Pose& oHead );

	//! Returns the pointer to the currently used HRIR dataset
	/**
	  * \important	Not thread safe
	  */
	bool GetHRTF( std::vector< ITAHDFTSpectra* >& vpHRTF ) const;

	//! Returns the currently used head pose
	/**
	  * \important	Not thread safe
	  */
	Pose GetHeadPose() const;
	
	//! Calculate the CTC filters
	/**
	  * Starts calculation
	  * \param vpSpectra vector of two-channel CTC filter spectra for each loudspeaker (call-by-ref), will update filter in vector if possible
	  * \return True, if calculation was possible
	  */
	bool CalculateFilter( std::vector< ITAHDFTSpectra* >& vpSpectra );

	//! Calculate the Wiener-Hopf factorization
	void WienerHopfFactorization(ITAHDFTSpectrum* voSpecIn, ITAHDFTSpectrum* voSpecOutPlus, ITAHDFTSpectrum* voSpecOutMinus);

protected:

private:
	const Config m_oConfig;			//!< CTC Configuration

	ITAAtomicFloat m_fBeta;			//!< Beta parameter (regularization)
	std::vector< float > m_vfDelayTime;	//!< Add a delay [seconds] to the resulting CTC filter (individual channels)
	ITAAtomicInt m_iOptimization;	//!< Optimization (see Config enum)
	const DAFFContentIR* m_pHRIR;	//!< HRIR dataset pointer
	
	Pose m_oHeadPose;				//!< Current head Pose data
	std::vector< std::vector< Config::ImageSource* >* > m_voImageSources;	//!< Image Source Data
	std::vector< Wall* > m_oCaveWalls; //!< CAVE walls data
	std::vector< VistaVector3D* > m_voCaveVertices; //!< contains all corner indices of all CAVE walls

	ITAFFT m_fft, m_ifft;			//!< Internal FFT and IFFT transformations
	ITASampleFrame m_sfCTC_temp;	//!< Internal CTC helper

	std::vector< double > m_vdWeights;				//!< Diagonal values for the weighting matrix (W or Z), only non-zero entries allowed
	std::vector< ITAHDFTSpectra* > m_vpHRTFs;		//!< N-dim vector with two-channel HRTF sets for each LS direction
	std::vector< ITAHDFTSpectra* > m_vpHelper2x2;	//!< Two-by-two helper matrix
	ITAHDFTSpectrum* t;		//!< Helper
	ITAHDFTSpectrum* det;	//!< Helper

	//! Adds a HRIR into the target filter
	/**
	  * @param oLoudspeakerPose	Pose of loudspeaker (or virtual source)
	  * @param bOutOfRange	Indicator if the HRIR data for the required position is out of range
	  * @param sfTargetIR	Target impulse response, where the HRIR will be placed by mul-adding with given gain
	  *
	  * @return True, if samples from HRIR could be copied into target filter, false, if target filter is too short
	  */
	bool AddHRIR( const Pose& oLoudspeakerPose, ITASampleFrame& sfTargetIR, bool& bOutOfRange, double dGain = 1.0f ) const;
	void CalculateBRIR( const Pose& oLoudspeakerPose, ITASampleFrame& sfBRIR, bool& bOutOfRange, const int loudspeakerID  ) const;
	void GenerateImageSources(); //!< Calculate all image sources for a fixed geometry
	void propagateVS(const Config::ImageSource* parent, std::vector<Config::ImageSource*>* thisSpeakersVS); //!< recursiv helper function for function "GenerateImageSources()"
	void DetermineVisibleImageSources(const Pose& oHeadPose ,std::vector<Config::ImageSource*>* thisSpeakersVS,std::vector<Config::ImageSource*>* visibleVS ) const; //!< Determine which image sources are visibile for a given user position

	friend class ITACTCStreamFilter;
};

#endif // INCLUDE_WATCHER_ITA_N_CTC
