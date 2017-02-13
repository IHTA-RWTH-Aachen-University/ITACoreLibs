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

#ifndef INCLUDE_WATCHER_ITA_CONVOLUTION_DEFINITIONS
#define INCLUDE_WATCHER_ITA_CONVOLUTION_DEFINITIONS

#if ( defined WIN32 ) && !( defined ITA_CONVOLUTION_STATIC )
 #ifdef ITA_CONVOLUTION_EXPORT
  #define ITA_CONVOLUTION_API __declspec( dllexport )
 #else
  #define ITA_CONVOLUTION_API __declspec( dllimport )
 #endif
#else
 #define ITA_CONVOLUTION_API
#endif

#endif // INCLUDE_WATCHER_ITA_CONVOLUTION_DEFINITIONS
