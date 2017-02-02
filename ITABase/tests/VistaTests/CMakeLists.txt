cmake_minimum_required( VERSION 2.8 )

project( VistaTests )
list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )


vista_use_package( VistaCoreLibs REQUIRED COMPONENTS VistaInterProcComm FIND_DEPENDENCIES )


add_executable( VistaTickerTest VistaTickerTest.cpp )
target_link_libraries( VistaTickerTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( VistaTickerTest )
vista_install( VistaTickerTest )
vista_create_default_info_file( VistaTickerTest )

set_property( TARGET VistaTickerTest PROPERTY FOLDER "ITACoreLibs/Tests/Vista" )
