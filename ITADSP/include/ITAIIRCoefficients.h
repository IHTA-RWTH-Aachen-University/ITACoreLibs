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

#ifndef IW_ITA_IIR_COEFFICIENTS
#define IW_ITA_IIR_COEFFICIENTS

#include <ITADSPDefinitions.h>
#include <ITAIIRCoefficients.h>

#include <vector>
#include <string>

namespace ITADSP
{
	struct CIIRCoefficients
	{
		unsigned int uiOrder;
		bool is_ARMA;
		std::string design_algorithm;
		std::vector< float > vfNumerator;
		std::vector< float > vfDenominator;
		
		CIIRCoefficients( unsigned int uiOrder = 0, bool is_ARMA_init = true )
		{
			is_ARMA = is_ARMA_init;
			InitializeOrder( uiOrder );
		};


		void InitializeOrder( unsigned int uiOrder_ )
		{
			uiOrder = uiOrder_;
			if( is_ARMA )
				vfNumerator.resize( uiOrder + 1 );
			else
				vfNumerator.resize( 1 );
			
			vfDenominator.resize( uiOrder + 1 );
		};

		inline void SetZero()
		{

		};

		inline void SetIdentity()
		{
			SetZero();
			vfDenominator[ 0 ] = 1.0f;
		};
	};

}


#endif // IW_ITA_IIR_COEFFICIENTS
