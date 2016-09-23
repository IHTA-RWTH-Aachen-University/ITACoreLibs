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

//! Quantization type
ITA_BASE_API enum struct ITAQuantization
{
	ITA_UNKNOWN_QUANTIZATION,
	ITA_INT16,
	ITA_INT20,
	ITA_INT24,
	ITA_INT32,
	ITA_FLOAT,
	ITA_DOUBLE
};

//! Return quantization as human readible string
ITA_BASE_API std::string toString( ITAQuantization eQuantization );

//! Domain type
ITA_BASE_API enum struct ITADomain
{
	ITA_UNKNOWN_DOMAIN,
	ITA_TIME_DOMAIN,
	ITA_FREQUENCY_DOMAIN,
	ITA_SPHERICAL_HARMONICS_DOMAIN,
};

//! Return domain as human readible string
ITA_BASE_API std::string toString( ITADomain eDomain );

struct ITA_BASE_API ITAAudiofileProperties
{
	inline ITAAudiofileProperties()
	{
		eQuantization = ITAQuantization::ITA_FLOAT;
		eDomain = ITADomain::ITA_TIME_DOMAIN;
		iChannels = -1;
		dSampleRate = 44100.0f;
		iLength = -1;
	};

	ITAQuantization eQuantization;
	ITADomain eDomain;
	int iChannels;
	double dSampleRate;
	int iLength;
	std::string sComment;
} ;

//! Print audio file properties to console
ITA_BASE_API void print( const ITAAudiofileProperties& props );

#endif // INCLUDE_WATCHER_ITA_AUDIOFILE_COMMON
