cmake_minimum_required( VERSION 2.8 )

project( VistaTests )
list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )

vista_use_package( VistaCoreLibs REQUIRED COMPONENTS VistaInterProcComm FIND_DEPENDENCIES )

if( WIN32 AND ITA_VISTA_BUILD_STATIC )
	list( APPEND VISTA_USE_PACKAGE_LIBRARIES Ws2_32 Winmm )
endif( )

add_executable( VistaTickerTest VistaTickerTest.cpp )
target_link_libraries( VistaTickerTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( VistaTickerTest )
vista_install( VistaTickerTest )
vista_create_default_info_file( VistaTickerTest )

set_property( TARGET VistaTickerTest PROPERTY FOLDER "ITACoreLibs/Tests/Vista" )


add_executable( VistaNetIPTest VistaNetIPTest.cpp )
target_link_libraries( VistaNetIPTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( VistaNetIPTest )
vista_install( VistaNetIPTest )
vista_create_default_info_file( VistaNetIPTest )

set_property( TARGET VistaNetIPTest PROPERTY FOLDER "ITACoreLibs/Tests/Vista" )
