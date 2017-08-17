cmake_minimum_required( VERSION 2.8 )

project( ITADSPTest )
list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )


vista_use_package( ITABase REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITADSP REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITADataSources REQUIRED FIND_DEPENDENCIES )


if( ITA_CORE_LIBS_BUILD_STATIC )
	add_definitions( -DITA_BASE_STATIC -DITA_DSP_STATIC )
endif( )

if( ITA_VISTA_BUILD_STATIC )
	add_definitions( -DVISTATOOLS_STATIC -DVISTABASE_STATIC -DVISTAMATH_STATIC -DVISTAASPECTS_STATIC -DVISTAINTERPROCCOMM_STATIC )
endif( )


add_executable( DspFiltersTest DspFiltersTest.cpp )
target_link_libraries( DspFiltersTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( DspFiltersTest )
vista_install( DspFiltersTest )
vista_create_default_info_file( DspFiltersTest )

set_property( TARGET DspFiltersTest PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP/dspfilters" )

