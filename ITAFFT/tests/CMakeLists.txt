cmake_minimum_required( VERSION 2.8 )

if( NOT ITAFFT_COMMON_BUILD )

	project( ITAFFTTest )
	list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
	include( VistaCommon )
	
endif()

vista_use_package( ITAFFT REQUIRED FIND_DEPENDENCIES )

add_definitions( -DITA_BASE_DLL -DITA_FFT_DLL )

add_executable( ITAFFTTest test.cpp )
target_link_libraries( ITAFFTTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITAFFTTest )
vista_install( ITAFFTTest )
vista_create_default_info_file( ITAFFTTest )

set_property( TARGET ITAFFTTest PROPERTY FOLDER "ITATests/ITAFFT" )
