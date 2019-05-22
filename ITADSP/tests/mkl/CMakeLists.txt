cmake_minimum_required( VERSION 2.8 )

project( ITAMKLTest )
list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )

vista_use_package( MKL REQUIRED )

if( ITA_CORE_LIBS_BUILD_STATIC )
	add_definitions( -DITA_BASE_STATIC -DITA_FFT_STATIC )
endif( )


add_executable( lapacke_dgesvd_col lapacke_dgesvd_col.c )
target_link_libraries( lapacke_dgesvd_col ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( lapacke_dgesvd_col )
vista_install( lapacke_dgesvd_col )
vista_create_default_info_file( lapacke_dgesvd_col )

set_property( TARGET lapacke_dgesvd_col PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP/MKL" )


add_executable( lapacke_dgesvd_row lapacke_dgesvd_row.c )
target_link_libraries( lapacke_dgesvd_row ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( lapacke_dgesvd_row )
vista_install( lapacke_dgesvd_row )
vista_create_default_info_file( lapacke_dgesvd_row )

set_property( TARGET lapacke_dgesvd_row PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP/MKL" )
