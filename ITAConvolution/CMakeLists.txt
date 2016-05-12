cmake_minimum_required( VERSION 2.8 )

project( ITAConvolution )

list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )

# dependencies
vista_use_package( ITABASE REQUIRED FIND_DEPENDENCIES )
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


# compiler
add_definitions( -DITA_BASE_DLL -DITA_FFT_DLL -DITA_CONVOLUTION_DLL -DITA_CONVOLUTION_EXPORT )


# linker
add_library( ITAConvolution SHARED ${ITAConvolutionHeader} ${ITAConvolutionSources} )
target_link_libraries( ITAConvolution ${VISTA_USE_PACKAGE_LIBRARIES} )


# configure
vista_configure_lib( ITAConvolution )
vista_install( ITAConvolution )
set( ITACONVOLUTION_INCLUDE_OUTDIR "${CMAKE_CURRENT_SOURCE_DIR}/include" )
vista_create_cmake_configs( ITAConvolution )
vista_create_default_info_file( ITAConvolution )

set_property( TARGET ITAConvolution PROPERTY FOLDER "ITACoreLibs" )


# tests
set( ITACONVOLUTION_COMMON_BUILD TRUE )
add_subdirectory( "${CMAKE_CURRENT_SOURCE_DIR}/tests" )
