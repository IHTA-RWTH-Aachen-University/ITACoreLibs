cmake_minimum_required( VERSION 2.8 )

if( NOT ITASTREAMING_COMMON_BUILD )

	project( ITAStreamingTest )
	list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
	include( VistaCommon )
	
endif()

vista_use_package( ITAStreaming REQUIRED FIND_DEPENDENCIES )

add_definitions( -DITA_STREAMING_DLL )

add_executable( StreamingComponentTest StreamingComponentTest.cpp )
target_link_libraries( StreamingComponentTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( StreamingComponentTest )
vista_install( StreamingComponentTest )
vista_create_default_info_file( StreamingComponentTest )

set_property( TARGET StreamingComponentTest PROPERTY FOLDER "ITATests/ITAStreaming" )
