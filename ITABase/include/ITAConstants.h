/*
 * ----------------------------------------------------------------
 *
 *		ITA core libs
 *		(c) Copyright Institute of Technical Acoustics (ITA)
 *		RWTH Aachen University, Germany, 2015-2017
 *
 * ----------------------------------------------------------------
 *				    ____  __________  _______
 * 				   //  / //__   ___/ //  _   |
 *				  //  /    //  /    //  /_|  |
 * 				 //  /    //  /    //  ___   |
 *				//__/    //__/    //__/   |__|
 *
 *  ----------------------------------------------------------------
 *
 */

#ifndef INCLUDE_WATCHER_ITA_CONSTANTS
#define INCLUDE_WATCHER_ITA_CONSTANTS

// ITABase
#include <ITABaseDefinitions.h>

// STL
#include <cmath>
#include <numeric>
#include <limits>

namespace ITAConstants
{
	// Pi constants (float)
	static float HALF_PI_F = std::acos( 0.0f );
	static float PI_F = std::acos( -1.0f );
	static float TWO_PI_F = 2 * std::acos( -1.0f );

	// Pi constants (double)
	static double HALF_PI_D = std::acos( 0.0 );
	static double PI_D = std::acos( -1.0 );
	static double TWO_PI_D = 2 * std::acos( -1.0 );

	// Pi constants (literals, float)
	static float PI_F_L = 3.14159265358979323846264338327950288419716939937510f;
	static float TWO_PI_F_L = 6.283185307179586476925286766559f;
	static float HALF_PI_F_L = 1.5707963267948966192313216916397514f;

	// Pi constants (literals, double)
	static double PI_D_L = 3.14159265358979323846264338327950288419716939937510f;
	static double TWO_PI_D_L = 6.283185307179586476925286766559f;
	static double HALF_PI_D_L = 1.5707963267948966192313216916397514f;

	// Epsilon (distance quantization)
	static float EPS_F_L = 1.0e-5f; // 10 micro meter
	static double EPS_D_L = 1.0e-5f; // 10 micro meter

	// Log-scale limits
	static float INFINITY_F = std::numeric_limits< float >::infinity();
	static float MINUS_INFINITY_F = -std::numeric_limits< float >::infinity();
	static double INFINITY_D = std::numeric_limits< double >::infinity();
	static double MINUS_INFINITY_D = -std::numeric_limits< double >::infinity();
};

#endif // INCLUDE_WATCHER_ITA_CONSTANTS
