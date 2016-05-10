cmake_minimum_required( VERSION 2.8 )

if( NOT ITABASE_COMMON_BUILD )

	project( SampleBufferTest )
	list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
	include( VistaCommon )
	
endif()

vista_use_package( ITABase REQUIRED )

add_definitions( -DITA_BASE_DLL )

add_executable( SampleBufferTest SampleBufferTest.cpp )
target_link_libraries( SampleBufferTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( SampleBufferTest )
vista_install( SampleBufferTest )
vista_create_default_info_file( SampleBufferTest )

set_property( TARGET SampleBufferTest PROPERTY FOLDER "ITATests/ITABase" )
