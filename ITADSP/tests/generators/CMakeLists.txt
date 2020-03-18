cmake_minimum_required( VERSION 2.8 )

project( ITADSPGeneratorsTest )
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


add_executable( ITADSPIIRFilterGeneratorTest ITADSPIIRFilterGeneratorTest.cpp )
target_link_libraries( ITADSPIIRFilterGeneratorTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITADSPIIRFilterGeneratorTest )
vista_install( ITADSPIIRFilterGeneratorTest )
vista_create_default_info_file( ITADSPIIRFilterGeneratorTest )

set_property( TARGET ITADSPIIRFilterGeneratorTest PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP/generators" )

add_executable( ITADSPThirdOctaveFilterGeneratorFIRTest ITADSPThirdOctaveFilterGeneratorFIRTest.cpp )
target_link_libraries( ITADSPThirdOctaveFilterGeneratorFIRTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITADSPThirdOctaveFilterGeneratorFIRTest )
vista_install( ITADSPThirdOctaveFilterGeneratorFIRTest )
vista_create_default_info_file( ITADSPThirdOctaveFilterGeneratorFIRTest )

set_property( TARGET ITADSPThirdOctaveFilterGeneratorFIRTest PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP/generators" )
