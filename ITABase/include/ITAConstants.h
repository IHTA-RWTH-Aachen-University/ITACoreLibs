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
// $Id: ITAConstants.h 1785 2011-04-12 18:02:47Z fwefers $

#ifndef INCLUDE_WATCHER_ITA_CONSTANTS
#define INCLUDE_WATCHER_ITA_CONSTANTS

// ITABase
#include <ITABaseDefinitions.h>

// STL
#include <cmath>
#include <limits>

namespace ITAConstants
{

	// Pi-Konstanten (float)
	static float HALF_PI_F = std::acos(0.0f);
	static float PI_F = std::acos(-1.0f);
	static float TWO_PI_F = 2 * std::acos(-1.0f);

	// Pi-Konstanten (double)
	static double HALF_PI_D = std::acos(0.0);
	static double PI_D = std::acos(-1.0);
	static double TWO_PI_D = 2 * std::acos(-1.0);

	// Symbolische Konstante für den Verstärkungsfaktor -oo dB
	/* TODO: Dies ist hardgecodet eine verdammt große Double-Zahl.
			 Laut Internet ist die größte negative Zahl -1.79769313486231570 x 10^308.
			 Am besten wäre hier eine symbolische Minus-Unendlich.
			 Da muss noch geprüft werden, ob sich so etwas mit double
			 realisieren lässt [fwe]. */
	const double DECIBEL_MINUS_INFINITY = -1.5E-308;

};

#endif // INCLUDE_WATCHER_ITA_CONSTANTS
