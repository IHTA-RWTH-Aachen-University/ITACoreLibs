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
// $Id: ITABaseDefinitions.h 2900 2012-09-17 08:42:42Z fwefers $

#ifndef INCLUDE_WATCHER_ITA_STREAMING_DEFINITIONS
#define INCLUDE_WATCHER_ITA_STREAMING_DEFINITIONS

// Import-/Export-Konventionen für die Bibliothek definieren
#ifdef ITA_STREAMING_DLL
	// Dynamische Bibliothek
	#ifdef ITA_STREAMING_EXPORT
		#define ITA_STREAMING_API __declspec(dllexport)
	#else
		#define ITA_STREAMING_API __declspec(dllimport)
	#endif
#else
	// Statische Bibliothek
	#define ITA_STREAMING_API
#endif

#endif // INCLUDE_WATCHER_ITA_STREAMING_DEFINITIONS
