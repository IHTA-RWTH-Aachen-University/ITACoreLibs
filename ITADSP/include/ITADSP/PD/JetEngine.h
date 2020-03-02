/*
 * ----------------------------------------------------------------
 *
 *		ITA core libs
 *		(c) Copyright Institute of Technical Acoustics (ITA)
 *		RWTH Aachen University, Germany, 2015-2019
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

#ifndef IW_ITA_DSP_PD_JET_ENGINE
#define IW_ITA_DSP_PD_JET_ENGINE

#include <ITADSPDefinitions.h>
#include <ITAThirdOctaveFilterbank.h>

#include <VistaTools/VistaRandomNumberGenerator.h>

#include <DspFilters/Butterworth.h>

#include <tbb/concurrent_queue.h>

#include <atomic>
#include <algorithm>
#include <atomic>
#include <vector>

class CITAIIRFilterEngine;
class CITAThirdOctaveFIRFilterGenerator;

const int g_iIIRFilterOrder = 1;
const int g_iChannels = 1;

namespace ITADSP
{
	namespace PD
	{

		//! Pure data patch implementation of a jet engine
		/**
		  * Manual implementation of the "jet engine" pure data patch (combining "forced flame" and "turbine") from Andy Farnell's Designing Sound
		  */
		class ITA_DSP_API CJetEngine
		{
		public:
			inline CJetEngine( double dSampleRate = 44100.0f, float fRPMInit = 1000.0f, bool bColdStart = true )
				: m_dSampleRate( dSampleRate )
			{
				m_vfTurbineBaseModeFrequencies = { 3097.0f, 4495.0f, 5588.0f, 7414.0f, 11000.0f };
				m_vfTurbineBaseModeAmplitudes = { 0.25f, 0.25f, 1.0f, 0.4f, 0.4f };

				m_vfRPMRange = { 1000.0f, 5000.0f };

				const float fCenterFrequency1 = 8000.0f;
				const float fQ1 = 0.5f;
				m_oForcedFlameBP1.setup( g_iIIRFilterOrder, float( dSampleRate ), fCenterFrequency1, fCenterFrequency1 / fQ1 );

				const float fCutoffFrequency1 = 120.0f;
				m_oForcedFlameHP1.setup( g_iIIRFilterOrder, float( dSampleRate ), fCutoffFrequency1 );

				const float fLPCutoffFrequency1 = 11000.0f;
				m_oJetEngineLP1.setup( g_iIIRFilterOrder, float( dSampleRate ), fLPCutoffFrequency1 );

				const float fLPCutoffFrequency2 = 0.1f;
				m_oJetEngineLP2.setup( 1, float( dSampleRate ), fLPCutoffFrequency2 );

				oCtxAudio.vfTurbineModePhaseShift = { 0, 0, 0, 0, 0 };
				oCtxAudio.vfTurbineModeFrequencies = { 0, 0, 0, 0, 0 };

				SetRPM( fRPMInit );

				if( !bColdStart )
				{
					// Run input low-pass for 3 secs (until 0.2 Hz LP died away on unit step function) to akkumulate
					// of the default input, otherwise there is a run-up from zero to target RPM value
					const float fNormalizedRPMInit = GetRPMNormalized( oCtxAudio.vfRPM );
					float fNormalizedRPMUpsample;
					float* pfNormalizedRPMUpsampleAlias = &fNormalizedRPMUpsample;
					for( int n = 0; n < ( int ) dSampleRate * 3; n++ )
					{
						fNormalizedRPMUpsample = fNormalizedRPMInit;
						m_oJetEngineLP2.process( 1, &pfNormalizedRPMUpsampleAlias );
					}
				}
			};

			inline virtual ~CJetEngine()
			{
			};

			virtual void SetRPM( float fNewRPM );
			virtual void Process( float* pfOutputBuffer, int iNumSamples );

		protected:
			// We'll protect data exchange between user and audio thread
			// with atomics, but a request, swap & acknowledge approach with
			// mutex / locking would be more elegant
			struct CAudioContext
			{
				std::atomic< float > vfRPM;
				std::vector< float > vfTurbineModeFrequencies;
				std::vector< float > vfTurbineModePhaseShift;
			} oCtxAudio;

			float GetRPMNormalized( float fRPM ) const;

		private:
			VistaRandomNumberGenerator oRNG;
			Dsp::SimpleFilter< Dsp::Butterworth::BandPass< g_iIIRFilterOrder >, g_iChannels > m_oForcedFlameBP1, m_oForcedFlameBP2, m_oForcedFlameBP3;
			Dsp::SimpleFilter< Dsp::Butterworth::HighPass< g_iIIRFilterOrder >, g_iChannels > m_oForcedFlameHP1;
			Dsp::SimpleFilter< Dsp::Butterworth::LowPass< 1 >, g_iChannels > m_oJetEngineLP1, m_oJetEngineLP2;

			std::vector< float > m_vfTurbineBaseModeFrequencies, m_vfTurbineBaseModeAmplitudes, m_vfRPMRange;

			float m_fTempSample;
			double m_dSampleRate;
		};
	}
}

#endif // IW_ITA_DSP_PD_JET_ENGINE
