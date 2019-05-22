cmake_minimum_required( VERSION 2.8 )

project( ITAFFT )

list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )

# dependencies
vista_use_package( ITABase REQUIRED FIND_DEPENDENCIES )
vista_use_package( fftw )
vista_find_package( MKL QUIET )
#vista_find_package( FFTS )

if ( NOT WIN32 )
	vista_use_package( Threads REQUIRED )
	list ( APPEND VISTA_USE_PACKAGE_LIBRARIES pthread )
endif ()

if( NOT DEFINED ITA_FFT_WITH_FFTW3 )
	set( ITA_FFT_WITH_FFTW3 ON CACHE BOOL "Build with FFTW3 for fast fourier transforms (will force the ITA libraries to select the GNU GPL license)" )
endif( )

if( NOT DEFINED ITA_FFT_WITH_INTEL_MKL10 )
	set( ITA_FFT_WITH_INTEL_MKL10 OFF CACHE BOOL "Build with Intel MKL for fast fourier transforms" )
endif( )

if( NOT DEFINED ITA_FFT_WITH_INTEL_TBB )
	set( ITA_FFT_WITH_INTEL_TBB OFF CACHE BOOL "Build with Intel TBB for fast fourier transforms" )
endif( )

if( NOT DEFINED ITA_FFT_WITH_FFTS )
	set( ITA_FFT_WITH_FFTS OFF CACHE BOOL "Build with FFTS for fast fourier transforms" )
endif( )


# includes
include_directories( "include" )


# sources
set( ITAFFTHeader
	include/ITAFFT.h
	include/ITAFFTDefinitions.h
	include/ITAFFTUtils.h
	)
set( ITAFFTSources
	src/ITAFFT.cpp
	src/ITAFFTBackend.h
	src/ITAFFTFactory.h
	src/ITAFFTRealization.h
	src/ITAFFTUtils.cpp
	)	

set( ITA_SELECTIVE_LICENSE_DEPENDENCY_GPL OFF )
if( ITA_FFT_WITH_FFTW3 )
	set( ITAFFTSources "${ITAFFTSources}" src/FFTW3Backend.h src/FFTW3Backend.cpp )
	add_definitions( -DITAFFT_WITH_FFTW3 )	
endif( )

if( ITA_FFT_WITH_INTEL_MKL10 )
	set( ITAFFTSources "${ITAFFTSources}" src/MKL10Backend.h src/MKL10Backend.cpp )
	add_definitions( -DITAFFT_WITH_MKL10 )
endif( )
	

# compiler settings
if( ITA_VISTA_BUILD_STATIC )
	add_definitions( -DVISTABASE_STATIC -DVISTAMATH_STATIC -DVISTAASPECTS_STATIC -DVISTATOOLS_STATIC -DVISTAINTERPROCCOMM_STATIC )
endif( )
if( BUILD_SHARED_LIBS )
	add_definitions( -DITA_FFT_EXPORT )
else( )
	add_definitions( -DITA_BASE_STATIC -DITA_FFT_STATIC )
endif( )

if( NOT WIN32 )
	add_definitions( -std=gnu++11 )
endif( )


# linker
add_library( ITAFFT ${ITAFFTHeader} ${ITAFFTSources} )
target_link_libraries( ITAFFT ${VISTA_USE_PACKAGE_LIBRARIES} )


# selective license

if( ITA_FFT_WITH_FFTW3 )
	
	if( CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR )	
	
		# Take care of license here
		message( "FFTW3 requires copying under the terms of the GNU General Public License. This license includes a copyleft and may require your source code to be published under the same terms. Please respect the license agreements. Will include the GNU GPL COPYING file into distribution." )
			
		set( SELECTED_LICENSE "GNU General Public License" )
		set( GPL_DEPENDENCIES "FFTW3" )
		configure_file( COPYING.proto ${CMAKE_CURRENT_SOURCE_DIR}/COPYING @ONLY )
		install( FILES COPYING DESTINATION . )

	else( )
	
		# Pass it on to parent
		set( ITA_SELECTIVE_LICENSE_DEPENDENCY_GPL ON PARENT_SCOPE )
		
	endif( )
	
endif( )


# config
vista_configure_lib( ITAFFT )
vista_install( ITAFFT )
set( ITAFFT_INCLUDE_OUTDIR "${CMAKE_CURRENT_SOURCE_DIR}/include" )
vista_create_cmake_configs( ITAFFT )
vista_create_default_info_file( ITAFFT )

set_property( TARGET ITAFFT PROPERTY FOLDER "ITACoreLibs" )


# tests
if( ITA_CORE_LIBS_WITH_TESTS )
	set( ITAFFT_COMMON_BUILD TRUE )
	add_subdirectory( "${CMAKE_CURRENT_SOURCE_DIR}/tests" )
endif( )
