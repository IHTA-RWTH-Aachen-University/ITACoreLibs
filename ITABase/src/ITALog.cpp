#include <ITACriticalSection.h>
#include <ITALog.h>
#include <stdarg.h>
#include <stdio.h>
#include <string>

#ifdef WIN32
#	include <windows.h>
#endif

#define DEBUG_PRINTF_BUFSIZE 16384

static ITACriticalSection g_csDebugPrintf;
static char g_pszDebugPrintfBuf[DEBUG_PRINTF_BUFSIZE];


void italog_printf( const char* pszModuleName, int iFlags, const char* format... )
{
	std::string sCombinedPreamble = "";
	if( iFlags & ( ITALOG_MODULENAME + ITALOG_SHORTNAME ) )
	{
		sCombinedPreamble += pszModuleName;
		sCombinedPreamble += ": ";
	}

	// Source: VADebug by fwe
	va_list args;
	va_start( args, format );
#ifdef WIN32
	printf_s( "%s", sCombinedPreamble.c_str( ) );
#else
	printf( "%s", sCombinedPreamble.c_str( ) );
#endif
	vfprintf( stdout, format, args );
	va_end( args );

	return;
};

#ifdef WIN32
void italog_msvc( const char* pszModuleName, int iFlags, const char* format... )
{
	g_csDebugPrintf.enter( );

	int pos = 0;
	if( iFlags & ( ITALOG_MODULENAME + ITALOG_SHORTNAME ) )
		pos = sprintf_s( g_pszDebugPrintfBuf, DEBUG_PRINTF_BUFSIZE, "%s: ", pszModuleName );

	va_list args;
	va_start( args, format );
	vsprintf_s( g_pszDebugPrintfBuf + pos, DEBUG_PRINTF_BUFSIZE - pos, format, args );
	va_end( args );

	OutputDebugStringA( g_pszDebugPrintfBuf );
	g_csDebugPrintf.leave( );

	return;
}

#endif
