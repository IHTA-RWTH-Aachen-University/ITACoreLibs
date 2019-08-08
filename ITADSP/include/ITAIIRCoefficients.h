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

#ifndef IW_ITA_IIR_COEFFICIENTS
#define IW_ITA_IIR_COEFFICIENTS

#include <ITADSPDefinitions.h>
#include <ITAIIRCoefficients.h>

#include <vector>
#include <string>

namespace ITADSP
{
	enum FilterDesignAlgorithm //used to select the algorithm used to design filter coefficients
	{
		UNSPECIFIED = 0,
		BURG = 1, //Use the Burg algorithm for designing the filter coefficients
	};

	struct CIIRCoefficients
	{
		unsigned int uiOrder;
		bool is_ARMA;
		int design_algorithm;
		std::vector< float > vfNumerator;
		std::vector< float > vfDenominator;
		
		CIIRCoefficients( unsigned int uiOrder = 0, bool is_ARMA_init = true )
			: design_algorithm( ITADSP::UNSPECIFIED )
		{
			Initialise(uiOrder, is_ARMA_init);
		};


		void Initialise( unsigned int uiOrder_, bool is_ARMA_ )
		{
			is_ARMA = is_ARMA_;
			uiOrder = uiOrder_;
			if( is_ARMA )
				vfNumerator.resize( uiOrder + 1 );
			else
				vfNumerator.resize( 1 );
			
			vfDenominator.resize( uiOrder + 1 );
		};

		void InitialiseOrder(unsigned int uiOrder_ )
		{
			uiOrder = uiOrder_;
			if (is_ARMA)
				vfNumerator.resize(uiOrder + 1);
			else
				vfNumerator.resize(1);

			vfDenominator.resize(uiOrder + 1);
		};

		inline void SetZero()
		{
			for( size_t i = 1; i < vfNumerator.size(); i++ )
				vfNumerator[ i ] = 0.0f;
		};

		inline void SetIdentity()
		{
			SetZero();
			vfNumerator[ 0 ] = 1;
			vfDenominator[ 0 ] = 1.0f;
			for( size_t i = 1; i < vfDenominator.size(); i++ )
				vfDenominator[ i ] = 0.0f;
		};
	};

}


#endif // IW_ITA_IIR_COEFFICIENTS
