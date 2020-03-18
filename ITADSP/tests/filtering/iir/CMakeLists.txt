cmake_minimum_required( VERSION 2.8 )

project( ITADSPIIRFilteringTest )
list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )


vista_use_package( ITABase REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITADSP REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITADataSources REQUIRED FIND_DEPENDENCIES )


if( ITA_CORE_LIBS_BUILD_STATIC )
	add_definitions( -DITA_BASE_STATIC -DITA_DSP_STATIC -DITA_DATA_SOURCES_STATIC -DITA_CONVOLUTION_STATIC )
endif( )

if( ITA_VISTA_BUILD_STATIC )
	add_definitions( -DVISTATOOLS_STATIC -DVISTABASE_STATIC -DVISTAMATH_STATIC -DVISTAASPECTS_STATIC -DVISTAINTERPROCCOMM_STATIC )
endif( )


add_executable( ITADSPBiquadTest ITADSPBiquadTest.cpp )
target_link_libraries( ITADSPBiquadTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITADSPBiquadTest )
vista_install( ITADSPBiquadTest )
vista_create_default_info_file( ITADSPBiquadTest )

set_property( TARGET ITADSPBiquadTest PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP/filtering/iir" )


add_executable( ITADSPIIRFilterTest ITADSPIIRFilterTest.cpp )
target_link_libraries( ITADSPIIRFilterTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITADSPIIRFilterTest )
vista_install( ITADSPIIRFilterTest )
vista_create_default_info_file( ITADSPIIRFilterTest )

set_property( TARGET ITADSPIIRFilterTest PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP/filtering/iir" )
