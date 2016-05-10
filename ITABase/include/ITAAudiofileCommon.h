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
// $Id: ITAAudiofileCommon.h,v 1.7 2009-01-18 02:04:10 stienen Exp $

#ifndef INCLUDE_WATCHER_ITA_AUDIOFILE_COMMON
#define INCLUDE_WATCHER_ITA_AUDIOFILE_COMMON

#include <ITABaseDefinitions.h>

#include <string>

ITA_BASE_API typedef enum
{
	ITA_UNKNOWN_QUANTIZATION,
	ITA_INT16,
	ITA_INT20,
	ITA_INT24,
	ITA_INT32,
	ITA_FLOAT,
	ITA_DOUBLE
} ITAQuantization;

// Name einer Quantisierung als Zeichenkette (Deutsch) zurückgeben
ITA_BASE_API  std::string toString(ITAQuantization eQuantization);

ITA_BASE_API typedef enum
{
	ITA_UNKNOWN_DOMAIN,
	ITA_TIME_DOMAIN,
	ITA_FREQUENCY_DOMAIN
} ITADomain;

// Name einer Domäne als Zeichenkette (Deutsch) zurückgeben
ITA_BASE_API std::string toString(ITADomain eDomain);

ITA_BASE_API  typedef struct
{
	ITAQuantization eQuantization;
	ITADomain eDomain;
	unsigned int uiChannels;
	double dSamplerate;
	unsigned int uiLength;
	std::string sComment;
} ITAAudiofileProperties;

//! Audiodateieigenschaften auf der Konsole ausgeben
ITA_BASE_API void print(const ITAAudiofileProperties& props);

#endif // INCLUDE_WATCHER_ITA_AUDIOFILE_COMMON
