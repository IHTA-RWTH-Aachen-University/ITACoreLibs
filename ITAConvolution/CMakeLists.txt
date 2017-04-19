cmake_minimum_required( VERSION 2.8 )

project( ITAConvolution )

list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )

# dependencies
vista_use_package( ITABase REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITAFFT REQUIRED FIND_DEPENDENCIES )
vista_use_package( TBB REQUIRED )

# includes
include_directories( "include" )


# sources
set( ITAConvolutionHeader
	include/DSMBCConvolver.h
	include/DSMBCFilter.h
	include/DSMBCFilterPool.h
	include/DSMBCTrigger.h
	include/ITAConvolution.h
	include/ITAConvolutionDefinitions.h
	)
set( ITAConvolutionSources
	src/DSMBCConvolver.cpp
	src/DSMBCFilter.cpp
	src/DSMBCFilterPool.cpp
	src/ITAConvolution.cpp
	src/ITAConvolutionImpl.cpp
	src/ITAConvolutionImpl.h
	)	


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


# linker
add_library( ITAConvolution ${ITAConvolutionHeader} ${ITAConvolutionSources} )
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
