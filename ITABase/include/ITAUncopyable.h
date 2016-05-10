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
// $Id: ITAUncopyable.h 1785 2011-04-12 18:02:47Z fwefers $

#ifndef INCLUDE_WATCHER_ITA_UNCOPYABLE
#define INCLUDE_WATCHER_ITA_UNCOPYABLE

#include <ITABaseDefinitions.h>

// Idee: Scott Meyers - Effective C++

class ITA_BASE_API ITAUncopyable
{
protected:
	// Erlaubt für Unterklassen: Standardkonstruktor
	ITAUncopyable() {};

	// Erlaubt für Unterklassen: Destruktor
	virtual ~ITAUncopyable() {} 

private:
	// Verboten für alle: Kopierkonstruktor
	ITAUncopyable(const ITAUncopyable&) {}

	// Verboten für alle: Zuweisungsoperator
	ITAUncopyable& operator=(const ITAUncopyable&);
};

#endif // INCLUDE_WATCHER_ITA_UNCOPYABLE
