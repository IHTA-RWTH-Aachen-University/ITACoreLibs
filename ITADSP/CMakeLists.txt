cmake_minimum_required( VERSION 3.0 )

project( ITADSP )

list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )

# dependencies
vista_use_package( ITABase REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITAFFT REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITAConvolution REQUIRED FIND_DEPENDENCIES ) # required for FIR filtering (uses block convolver)
vista_use_package( TBB REQUIRED FIND_DEPENDENCIES )
vista_use_package( SPLINE REQUIRED FIND_DEPENDENCIES )
vista_use_package( DspFilters REQUIRED FIND_DEPENDENCIES )
vista_find_package( libjson OPTIONAL QUIET )
vista_find_package( MKL OPTIONAL QUIET )

if( NOT DEFINED ITA_DSP_WITH_JSON_SUPPORT )
	set( ITA_DSP_WITH_JSON_SUPPORT ${LIBJSON_FOUND} CACHE BOOL "Build ITA DSP with JSON support" )
endif( )

if( NOT ITA_DSP_WITH_INTEL_MKL_SUPPORT )
	set( ITA_DSP_WITH_INTEL_MKL_SUPPORT ${MKL_FOUND} CACHE BOOL "Build ITA DSP with Intel MKL support" )
endif( )

# includes
include_directories( "include" )


# sources
set( ITADSPHeader
	"include/ITADSP/PD/JetEngine.h"
	"include/ITADSP/ThirdOctaveFilterbank/IIRBurg.h"
	"include/ITADSPDefinitions.h"
	"include/ITASIMOVariableDelayLine.h"
	"include/ITASIMOVariableDelayLineBase.h"
	"include/ITAVariableDelayLine.h"
	"include/ITABiquad.h"
	"include/ITAIIRFilterGenerator.h"
	"include/ITAIIRFilterEngine.h"
	"include/ITAIIRUtils.h"
	"include/ITAIIRCoefficients.h"
	"include/ITAThirdOctaveFilterbank.h"
	"include/ITAThirdOctaveFilterbankFIR.h"
	"include/ITAThirdOctaveFilterbankIIR.h"
	"include/ITAThirdOctaveFIRFilterGenerator.h"
	)
set( ITADSPSources
	"src/ITADSP/PD/JetEngine.cpp"
	"src/ITADSP/ThirdOctaveFilterbank/IIRBurg.cpp"
	"src/ITASIMOVariableDelayLine.cpp"
	"src/ITASIMOVariableDelayLineBase.cpp"
	"src/ITABiquad.cpp"
	"src/ITAIIRUtils.cpp"
	"src/ITAIIRFilterGenerator.cpp"
	"src/ITAIIRFilterEngine.cpp"
	"src/ITAThirdOctaveFilterbank.cpp"
	"src/ITAThirdOctaveFilterbankIIR.cpp"
	"src/ITAThirdOctaveFilterbankFIR.cpp"
	"src/ITAThirdOctaveFIRFilterGenerator.cpp"
	"src/ITAThirdOctaveFilterbankIIRCoefficients.h"
	"src/ITAVariableDelayLine.cpp"
	)	


# compiler settings
if( ITA_VISTA_BUILD_STATIC )
	add_definitions( -DVISTABASE_STATIC -DVISTAMATH_STATIC -DVISTAASPECTS_STATIC -DVISTATOOLS_STATIC -DVISTAINTERPROCCOMM_STATIC )
	if( WIN32 )
		list( APPEND VISTA_USE_PACKAGE_LIBRARIES Ws2_32 )
	endif( )
endif( )
if( BUILD_SHARED_LIBS )
	add_definitions( -DITA_DSP_EXPORT )
else( )
	add_definitions( -DITA_DSP_STATIC -DITA_FFT_STATIC -DITA_BASE_STATIC -DITA_CONVOLUTION_STATIC )
endif( )

if( NOT WIN32 )
	add_definitions( -std=gnu++11)
endif( )


if( ITA_DSP_WITH_JSON_SUPPORT )
	vista_use_package( libjson REQUIRED )
	add_definitions( -DWITH_JSON_SUPPORT )
endif( )

# linker
add_library( ITADSP ${ITADSPHeader} ${ITADSPSources} )
target_link_libraries( ITADSP ${VISTA_USE_PACKAGE_LIBRARIES} )


# configure
vista_configure_lib( ITADSP )
vista_install( ITADSP )
set( ITADSP_INCLUDE_OUTDIR "${CMAKE_CURRENT_SOURCE_DIR}/include" )
vista_create_cmake_configs( ITADSP )
vista_create_default_info_file( ITADSP )

set_property( TARGET ITADSP PROPERTY FOLDER "ITACoreLibs" )


# apps
if( ITA_CORE_LIBS_WITH_APPS )
	set( ITA_DSP_COMMON_BUILD TRUE )
	#add_subdirectory( "${CMAKE_CURRENT_SOURCE_DIR}/apps" )
endif( )


# tests
if( ITA_CORE_LIBS_WITH_TESTS )
	set( ITA_DSP_COMMON_BUILD TRUE )
	add_subdirectory( "${CMAKE_CURRENT_SOURCE_DIR}/tests" )
endif( )


# benchmarks
if( ITA_CORE_LIBS_WITH_BENCHMARKS )
	set( ITA_DSP_COMMON_BUILD TRUE )
	add_subdirectory( "${CMAKE_CURRENT_SOURCE_DIR}/benchmarks" )
endif( )
