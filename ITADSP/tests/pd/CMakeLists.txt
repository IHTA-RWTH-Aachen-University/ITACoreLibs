cmake_minimum_required( VERSION 2.8 )

project( ITADSPTest )
list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )


vista_use_package( VistaTools REQUIRED FIND_DEPENDENCIES )
vista_use_package( DspFilters REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITABase REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITADSP REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITADataSources REQUIRED FIND_DEPENDENCIES )


if( ITA_CORE_LIBS_BUILD_STATIC )
	add_definitions( -DITA_BASE_STATIC -DITA_DSP_STATIC -DITA_DATA_SOURCES_STATIC -DITA_CONVOLUTION_STATIC )
endif( )

if( ITA_VISTA_BUILD_STATIC )
	add_definitions( -DVISTATOOLS_STATIC -DVISTABASE_STATIC -DVISTAMATH_STATIC -DVISTAASPECTS_STATIC -DVISTAINTERPROCCOMM_STATIC )
endif( )


add_executable( ITADSP_pd_forced_flame ITADSP_pd_forced_flame.cpp )
target_link_libraries( ITADSP_pd_forced_flame ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITADSP_pd_forced_flame )
vista_install( ITADSP_pd_forced_flame )
vista_create_default_info_file( ITADSP_pd_forced_flame )

set_property( TARGET ITADSP_pd_forced_flame PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP/pd" )
