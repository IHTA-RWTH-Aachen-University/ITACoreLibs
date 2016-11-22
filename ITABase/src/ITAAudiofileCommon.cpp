#include "ITAAudiofileCommon.h"

#include <cstdio>

std::string toString( ITAQuantization eQuantization )
{
	switch( eQuantization )
	{
	case ITAQuantization::ITA_INT16: return "Integer with 16-Bit";
	case ITAQuantization::ITA_INT20: return "Integer with 20-Bit";
	case ITAQuantization::ITA_INT24: return "Integer with 24-Bit";
	case ITAQuantization::ITA_INT32: return "Integer with 32-Bit";
	case ITAQuantization::ITA_FLOAT: return "Floating point with 32-Bit";
	case ITAQuantization::ITA_DOUBLE: return "Floating point with 64-Bit";
	default: return "Unkown";
	}
}

std::string toString( ITADomain eDomain )
{
	return ( eDomain == ITADomain::ITA_TIME_DOMAIN ? "time domain" : "frequency domain" );
}

void print( const ITAAudiofileProperties& props )
{
	printf( "%s | %0.1f Hz | %i channels | %s | length: %i Samples",
		toString( props.eDomain ).c_str(),
		props.dSampleRate,
		props.iChannels,
		toString( props.eQuantization ).c_str(),
		props.iLength );

	if( !props.sComment.empty() )
		printf( " | Comment: \"%s\"", props.sComment.c_str() );
	
	printf( "\n" );
}
