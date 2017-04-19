cmake_minimum_required( VERSION 2.8 )

project( ita_convoi )
list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )

vista_use_package( ITAConvolution REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITADataSources REQUIRED FIND_DEPENDENCIES )
vista_use_package( VistaCoreLibs REQUIRED COMPONENTS VistaTools )

if( NOT ITA_CORE_LIBS_INSTALL_WITH_DLLS )
	set( ITA_CORE_LIBS_INSTALL_WITH_DLLS ON CACHE BOOL "Install ita_convoi with depending DLLs (use this switch with care)" )	
endif( )

if( NOT ITA_CORE_LIBS_BUILD_STATIC )
	add_definitions( -DITA_BASE_STATIC -DITA_FFT_STATIC -DITA_CONVOLUTION_STATIC -DITA_DATA_SOURCES_STATIC )
endif( )

if( NOT WIN32 )
	add_definitions( -std=gnu++11 )
	list( APPEND VISTA_USE_PACKAGE_LIBRARIES ncurses )
endif( )

add_executable( ita_convoi "ita_convoi.cpp" )
target_link_libraries( ita_convoi ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_set_target_msvc_arguments( ita_convoi "lang_short.wav rir_2s.wav" )

vista_configure_app( ita_convoi )
vista_install( ita_convoi )
vista_create_default_info_file( ita_convoi )

set_property( TARGET ita_convoi PROPERTY FOLDER "ITACoreLibs/Apps/ITAConvolution" )

if( ITA_CORE_LIBS_INSTALL_WITH_DLLS )
	vista_install_all_dlls( bin )
endif( )
