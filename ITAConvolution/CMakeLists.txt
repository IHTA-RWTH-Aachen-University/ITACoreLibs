cmake_minimum_required( VERSION 2.8 )

project( ITAConvolution )

list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )

if( NOT DEFINED ITA_CONVOLUTION_UPCONV_WITH_POWER_SAVER )
	set( ITA_CONVOLUTION_UPCONV_WITH_POWER_SAVER ON CACHE BOOL "Use power saving mode for uniform partitioned convolution (do not convolve blocks with zeros)" )
endif( )

if( NOT DEFINED ITA_CONVOLUTION_WITH_NUPCONV )
	set( ITA_CONVOLUTION_WITH_NUPCONV OFF CACHE BOOL "Build with non-uniform partitioned convolution engine" )
endif( )

if( NOT DEFINED ITA_CONVOLUTION_NUPCONV_WITH_PERFORMANCE_LOGGER )
	set( ITA_CONVOLUTION_NUPCONV_WITH_PERFORMANCE_LOGGER OFF CACHE BOOL "Include performance logger for non-uniform partitioned convolution" )
endif( )

if( NOT DEFINED ITA_CONVOLUTION_NUPCONV_WITH_XML_READER )
	set( ITA_CONVOLUTION_NUPCONV_WITH_XML_READER OFF CACHE BOOL "Include XML read/write file format for non-uniform partitioned convolution filter segmentation" )
endif( )

# dependencies
vista_use_package( ITABase REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITAFFT REQUIRED FIND_DEPENDENCIES )
vista_use_package( TBB REQUIRED )

# includes
include_directories( "include" )


# sources
set( ITAConvolutionHeader
	"include/ITAUPConvolution.h"
	"include/ITAUPFilter.h"
	"include/ITAUPFilterPool.h"
	"include/ITAUPTrigger.h"
	"include/ITADirectConvolution.h"
	"include/ITAConvolutionDefinitions.h"
	)
set( ITAConvolutionSources
	"src/ITAUPConvolution.cpp"
	"src/ITAUPFilter.cpp"
	"src/ITAUPFilterPool.cpp"
	"src/ITADirectConvolution.cpp"
	"src/ITADirectConvolutionImpl.cpp"
	"src/ITADirectConvolutionImpl.h"
	)

if( ITA_CONVOLUTION_WITH_NUPCONV )
	list( APPEND ITAConvolutionHeader "include/LLC.h" "include/LLCDefinitions.h" "include/LLCFilter.h" )
	include( "src/LLC/_SourceFiles.cmake" )
endif( )

# compiler settings
if( ITA_VISTA_BUILD_STATIC )
	add_definitions( -DVISTABASE_STATIC -DVISTAMATH_STATIC -DVISTAASPECTS_STATIC -DVISTATOOLS_STATIC -DVISTAINTERPROCCOMM_STATIC )
endif( )
if( BUILD_SHARED_LIBS )
	add_definitions( -DITA_CONVOLUTION_EXPORT )
else( )
	add_definitions( -DITA_CONVOLUTION_STATIC -DITA_FFT_STATIC -DITA_BASE_STATIC -DITA_DATA_SOURCES_STATIC )
endif( )

if( NOT WIN32 )
	add_definitions( -std=gnu++11)
endif( )

if( ITA_CONVOLUTION_NUPCONV_WITH_PERFORMANCE_LOGGER )
	add_definitions( -DITA_CONVOLUTION_NUPCONV_WITH_PERFORMANCE_LOGGER )
endif( )

if( ITA_CONVOLUTION_NUPCONV_WITH_XML_READER )
	add_definitions( -DITA_CONVOLUTION_NUPCONV_WITH_XML_READER )
endif( )


# linker
add_library( ITAConvolution ${ITAConvolutionHeader} ${ITAConvolutionSources} ${ProjectSources} )
target_link_libraries( ITAConvolution ${VISTA_USE_PACKAGE_LIBRARIES} )


# configure
vista_configure_lib( ITAConvolution )
vista_install( ITAConvolution )
set( ITACONVOLUTION_INCLUDE_OUTDIR "${CMAKE_CURRENT_SOURCE_DIR}/include" )
vista_create_cmake_configs( ITAConvolution )
vista_create_default_info_file( ITAConvolution )

set_property( TARGET ITAConvolution PROPERTY FOLDER "ITACoreLibs" )


# apps
if( ITA_CORE_LIBS_WITH_APPS )
	set( ITACONVOLUTION_COMMON_BUILD TRUE )
	add_subdirectory( "${CMAKE_CURRENT_SOURCE_DIR}/apps" )
endif( )


# tests
if( ITA_CORE_LIBS_WITH_TESTS )
	set( ITACONVOLUTION_COMMON_BUILD TRUE )
	add_subdirectory( "${CMAKE_CURRENT_SOURCE_DIR}/tests" )
endif( )
