cmake_minimum_required( VERSION 2.8 )

project( ITABase )

list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )

# dependencies
vista_use_package( VistaCoreLibs REQUIRED COMPONENTS VistaBase VistaInterProcComm VistaTools FIND_DEPENDENCIES )
vista_use_package( sndfile )
vista_use_package( samplerate )
vista_use_package( IPP QUIET )
vista_use_package( SimpleIni QUIET )
vista_use_package( SPLINE REQUIRED )
vista_find_package( libjson OPTIONAL QUIET )

if ( NOT WIN32 )
	vista_use_package ( Threads REQUIRED )
	list ( APPEND VISTA_USE_PACKAGE_LIBRARIES pthread )
endif ()


if( NOT DEFINED ITA_BASE_WITH_FASTMATH_IPP )
	set( ITA_BASE_WITH_FASTMATH_IPP OFF CACHE BOOL "Build with IPP implementation of fast math ops (requires license for redistribution)" )
endif( )

if( NOT DEFINED ITA_BASE_WITH_FASTMATH_ASSEMBLER )
	set( ITA_BASE_WITH_FASTMATH_ASSEMBLER OFF CACHE BOOL "Build with assembler implementation of fast math ops" )
endif( )

if( NOT DEFINED ITA_BASE_WITH_SNDFILE )
	set( ITA_BASE_WITH_SNDFILE ON CACHE BOOL "Build with libsndfile to read/write audio samples for ITASampleFrame" )
endif( )

if( NOT DEFINED ITA_BASE_WITH_SAMPLERATE )
	set( ITA_BASE_WITH_SAMPLERATE ON CACHE BOOL "Build with libsamplerate to auto-convert between samplerates" )
endif( )

if( NOT DEFINED ITA_BASE_WITH_OLD_ATOMICS )
	set( ITA_BASE_WITH_OLD_ATOMICS OFF CACHE BOOL "Build with old atomic code for non-C++11 compatible compilers" )
endif( )

if( NOT DEFINED ITA_BASE_WITH_REGULAR_EXPRESSIONS )
	set( ITA_BASE_WITH_REGULAR_EXPRESSIONS OFF CACHE BOOL "Build with old regular expressions code for string manipulation" )
endif( )

if( NOT DEFINED ITA_BASE_WITH_CONFIG_OLD_IMPL )
	set( ITA_BASE_WITH_CONFIG_OLD_IMPL OFF CACHE BOOL "Build with old INI file configuration implementation (uses legacy regular expressions)" )
endif( )

if( NOT DEFINED ITA_BASE_WITH_OLD_RAVEN_OPS )
	set( ITA_BASE_WITH_OLD_RAVEN_OPS OFF CACHE BOOL "Build with old ITAOps helper functions implementation (legacy code for RAVEN compatibility, adds GPL-licensed libs!)" )
endif( )

if( ITA_BASE_WITH_REGULAR_EXPRESSIONS )
	vista_use_package( PCRE QUIET )
endif( )

if( NOT DEFINED ITA_BASE_WITH_JSON_SUPPORT )
	set( ITA_BASE_WITH_JSON_SUPPORT ${LIBJSON_FOUND} CACHE BOOL "Build ITA Base with JSON support" )
endif( )



# includes
include_directories( "include" )


# files
set( ITABaseHeader

	"include/ITABase/ITAProgress.h"
	"include/ITABase/Spline.h"

	"include/ITAAudioSample.h"
	"include/ITABaseDefinitions.h"
	"include/ITABlockMath.h"
	"include/ITABufferedAudioFileWriter.h"
	"include/ITAClock.h"
	"include/ITAConstants.h"
	"include/ITACriticalSection.h"
	"include/ITADataLog.h"
	"include/ITADebug.h"
	"include/ITAEndianness.h"
	"include/ITAException.h"
	"include/ITAFade.h"
	"include/ITAFastMath.h"
	"include/ITAFileSystemUtils.h"
	"include/ITAFiniteImpulseResponse.h"
	"include/ITAFunctors.h"
	"include/ITAHDFTSpectra.h"
	"include/ITAHDFTSpectrum.h"
	"include/ITAInterpolation.h"
	"include/ITAISO9613.h"
	"include/ITALog.h"
	"include/ITAMagnitudeSpectrum.h"
	"include/ITAMultichannelFiniteImpulseResponse.h"
	"include/ITANumericUtils.h"
	"include/ITASampleBuffer.h"
	"include/ITASampleFrame.h"
	"include/ITASampleTypeConversion.h"
	"include/ITASimpleConvolution.h"
	"include/ITASpectrum.h"
	"include/ITAStopWatch.h"
	"include/ITAStringUtils.h"
	"include/ITAThirdOctaveMagnitudeSpectrum.h"
	"include/ITATimeSeriesAnalyzer.h"
	"include/ITATypes.h"
	"include/ITAUncopyable.h"
	"include/ITAWholeOctaveMagnitudeSpectrum.h"
	"include/ITAWinPCClock.h"
	)
set( ITABaseSources
	"src/ITABlockMath.cpp"
	"src/ITABufferedAudioFileWriter.cpp"
	"src/ITAClock.cpp"
	"src/ITACriticalSection.cpp"
	"src/ITACriticalSectionImpl.h"
	"src/ITACriticalSectionPosixImpl.h"
	"src/ITACriticalSectionWin32Impl.h"
	"src/ITADebug.cpp"
	"src/ITAEndianness.cpp"
	"src/ITAException.cpp"
	"src/ITAFade.cpp"
	"src/ITAFileSystemUtils.cpp"
	"src/ITAFiniteImpulseResponse.cpp"
	"src/ITAHDFTSpectra.cpp"
	"src/ITAHDFTSpectrum.cpp"
	"src/ITAInterpolation.cpp"
	"src/ITAISO9613.cpp"
	"src/ITALog.cpp"
	"src/ITAMagnitudeSpectrum.cpp"
	"src/ITAMultichannelFiniteImpulseResponse.cpp"
	"src/ITANumericUtils.cpp"
	"src/ITASampleBuffer.cpp"
	"src/ITASampleFrame.cpp"
	"src/ITASampleTypeConversion.cpp"
	"src/ITASimpleConvolution.cpp"
	"src/ITASpectrum.cpp"
	"src/ITAStopWatch.cpp"
	"src/ITATypes.cpp"
	"src/ITAWinPCClock.cpp"
		
	"src/ITABase/ITAProgress.cpp"
	"src/ITABase/Spline.cpp"

	)


if( ITA_BASE_WITH_JSON_SUPPORT )
	vista_use_package( libjson REQUIRED )
	add_definitions( -DWITH_JSON_SUPPORT )
	list( APPEND ITABaseHeader "include/ITABase/UtilsJSON.h" )
	list( APPEND ITABaseSources "src/ITABase/UtilsJSON.cpp" )
endif( )


# Win32 implementations
if( WIN32 )
	list( APPEND ITABaseHeader "include/ITAHPT.h" "include/ITAMutex.h" "include/ITATimer.h" )
	list( APPEND ITABaseSources "src/ITAHPT.cpp" "src/ITAMutex.cpp" "src/ITATimer.cpp" )
else( )
	add_definitions( -DUSE_SIMPLEINI )
	list( APPEND ITABaseSources "src/ITAPosixRealtimeClock.cpp" "src/simpleini/SimpleIni.h" "src/simpleini/ConvertUTF.h" "src/simpleini/ConvertUTF.c"  )
	list( APPEND ITABaseSources "src/ITAConfigUtilsSimpleIniImpl.cpp" )
endif( )

if( VSNDFILE_FOUND AND ITA_BASE_WITH_SNDFILE  )
	set( ITABaseHeader "${ITABaseHeader}"
		"include/ITAAudiofileCommon.h"
		"include/ITAAudiofileReader.h"
		"include/ITAAudiofileWriter.h"
		)
	set( ITABaseSources "${ITABaseSources}" 
		"src/ITAAudiofileCommon.cpp"
		"src/ITAAudiofileReader.cpp"
		"src/ITAAudiofileWriter.cpp"
		"src/libsndfileAudiofileReader.cpp"
		"src/libsndfileAudiofileWriter.cpp"
		)
		add_definitions( -DITABASE_WITH_SNDFILE )
endif( )

if( VSAMPLERATE_FOUND AND ITA_BASE_WITH_SAMPLERATE )
	set( ITABaseHeader "${ITABaseHeader}" "include/ITAAudioSample.h" )
	set( ITABaseSources "${ITABaseSources}" "src/ITAAudioSample.cpp" )
endif( )

if( VIPP_FOUND AND ITA_BASE_WITH_FASTMATH_IPP )
	set( ITABaseSources "${ITABaseSources}" "src/ITAFastMathImplIPP.cpp" )
elseif( ITA_BASE_WITH_FASTMATH_ASSEMBLER )
	set( ITABaseSources "${ITABaseSources}" "src/ITAFastMathImplAssembler.cpp" ) # not recommended
else( )
	set( ITABaseSources "${ITABaseSources}" "src/ITAFastMathImpl.cpp" )
endif( )

if( ITA_BASE_WITH_OLD_ATOMICS )
	set( ITABaseHeader "${ITABaseHeader}" "include/ITAAtomicOps.h" "include/ITAAtomicPrimitives.h" )
	if( WIN32 )
		set( ITABaseSources "${ITABaseSources}" "src/ITAAtomicOpsWin32Impl.cpp" )
	else( )
		set( ITABaseSources "${ITABaseSources}" "src/ITAAtomicOpsGCCBuiltinsImpl.cpp" )
	endif( )
endif( )

if( ITA_BASE_WITH_OLD_RAVEN_OPS )
	if( NOT ITA_BASE_WITH_CONFIG_OLD_IMPL )
		message( FATAL_ERROR "ITABase old RAVEN ops requires regular expressions and old config implementation. Please activate." )
	endif( )
	if( NOT VSPLINE_FOUND )
		message( FATAL_ERROR "ITABase old RAVEN ops requires SPLINE, which was not found. Please provide." )
	endif( )
	set( ITABaseHeader "${ITABaseHeader}" "include/ITAOps.h" )
	set( ITABaseSources "${ITABaseSources}" "src/ITAOps.cpp" )
endif( )

if( VPCRE_FOUND AND ITA_BASE_WITH_REGULAR_EXPRESSIONS )
	add_definitions( -DPCRE_STATIC )
	list( APPEND ITABaseHeaders "include/ITAASCIITable.h" )
	list( APPEND ITABaseSources "src/ITAStringUtilsPCRE.cpp" "src/ITAASCIITable.cpp" )
else( )
	list( APPEND ITABaseSources "src/ITAStringUtils.cpp" )
endif( )

if( ITA_BASE_WITH_CONFIG_OLD_IMPL AND NOT ITA_BASE_WITH_CONFIG_SIMPLE_INI )
	if( NOT ITA_BASE_WITH_REGULAR_EXPRESSIONS )
		message( FATAL_ERROR "ITABase old config implementation requires regular expressions. Please activate." )
	endif( )
	list( APPEND ITABaseHeader "include/ITAConfigUtils.h" )
	list( APPEND ITABaseSources "src/ITAConfigUtils.cpp" "src/ITAConfigUtilsWin32Impl.cpp" )
endif( )


# preprocessor
if( BUILD_SHARED_LIBS )
	add_definitions( -DITA_BASE_EXPORT )
else( )
	add_definitions( -DITA_BASE_STATIC )
endif( )

if( ITA_VISTA_BUILD_STATIC )
	add_definitions( -DVISTABASE_STATIC -DVISTAMATH_STATIC -DVISTAASPECTS_STATIC -DVISTATOOLS_STATIC -DVISTAINTERPROCCOMM_STATIC )
	if( WIN32 )
		list( APPEND VISTA_USE_PACKAGE_LIBRARIES Ws2_32 )
	endif( )
endif( )

if( NOT WIN32 )
	add_definitions( -std=gnu++11 )
endif( )


# linker
add_library( ITABase ${ITABaseHeader} ${ITABaseSources} )
target_link_libraries( ITABase ${VISTA_USE_PACKAGE_LIBRARIES} )


# configure
vista_configure_lib( ITABase )
vista_install( ITABase )
set( ITABASE_INCLUDE_OUTDIR "${CMAKE_CURRENT_SOURCE_DIR}/include" )
vista_create_cmake_configs( ITABase )
vista_create_default_info_file( ITABase )

set_property( TARGET ITABase PROPERTY FOLDER "ITACoreLibs" )


# tests
if( ITA_CORE_LIBS_WITH_TESTS )
	set( ITABASE_COMMON_BUILD TRUE )
	add_subdirectory( "${CMAKE_CURRENT_SOURCE_DIR}/tests" )
endif( )
