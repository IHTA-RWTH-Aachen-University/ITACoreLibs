cmake_minimum_required( VERSION 2.8 )

if( NOT ITAFFT_COMMON_BUILD )

	project( ITAFFTTest )
	list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
	include( VistaCommon )
	
endif()

vista_use_package( ITAFFT REQUIRED FIND_DEPENDENCIES )

if( NOT ITA_CORE_LIBS_BUILD_STATIC )
	add_definitions( -DITA_BASE_STATIC -DITA_FFT_STATIC )
	message( "Linking FFT tests against static ITA core libs" )
endif( NOT ITA_CORE_LIBS_BUILD_STATIC )

add_executable( ITAFFTTest test.cpp )
target_link_libraries( ITAFFTTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITAFFTTest )
vista_install( ITAFFTTest )
vista_create_default_info_file( ITAFFTTest )

set_property( TARGET ITAFFTTest PROPERTY FOLDER "ITATests/ITAFFT" )
