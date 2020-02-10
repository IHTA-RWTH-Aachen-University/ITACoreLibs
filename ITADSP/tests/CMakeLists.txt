cmake_minimum_required( VERSION 2.8 )

project( ITADSPTest )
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


add_executable( ITADSPIIRFilterTest ITADSPIIRFilterTest.cpp )
target_link_libraries( ITADSPIIRFilterTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITADSPIIRFilterTest )
vista_install( ITADSPIIRFilterTest )
vista_create_default_info_file( ITADSPIIRFilterTest )

set_property( TARGET ITADSPIIRFilterTest PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP" )

add_executable( ITADSPIIRFilterGeneratorTest ITADSPIIRFilterGeneratorTest.cpp )
target_link_libraries( ITADSPIIRFilterGeneratorTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITADSPIIRFilterGeneratorTest )
vista_install( ITADSPIIRFilterGeneratorTest )
vista_create_default_info_file( ITADSPIIRFilterGeneratorTest )

set_property( TARGET ITADSPIIRFilterGeneratorTest PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP" )


add_executable( ITADSPBiquadTest ITADSPBiquadTest.cpp )
target_link_libraries( ITADSPBiquadTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITADSPBiquadTest )
vista_install( ITADSPBiquadTest )
vista_create_default_info_file( ITADSPBiquadTest )

set_property( TARGET ITADSPBiquadTest PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP" )


add_executable( ITADSPVariableDelayLineTest ITADSPVariableDelayLineTest.cpp )
target_link_libraries( ITADSPVariableDelayLineTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITADSPVariableDelayLineTest )
vista_install( ITADSPVariableDelayLineTest )
vista_create_default_info_file( ITADSPVariableDelayLineTest )

set_property( TARGET ITADSPVariableDelayLineTest PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP" )


add_executable( ITADSPSIMOVDLTest ITADSPSIMOVDLTest.cpp )
target_link_libraries( ITADSPSIMOVDLTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITADSPSIMOVDLTest )
vista_install( ITADSPSIMOVDLTest )
vista_create_default_info_file( ITADSPSIMOVDLTest )

set_property( TARGET ITADSPSIMOVDLTest PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP" )


add_executable( ITADSPThirdOctaveFilterGeneratorTest ITADSPThirdOctaveFilterGeneratorTest.cpp )
target_link_libraries( ITADSPThirdOctaveFilterGeneratorTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITADSPThirdOctaveFilterGeneratorTest )
vista_install( ITADSPThirdOctaveFilterGeneratorTest )
vista_create_default_info_file( ITADSPThirdOctaveFilterGeneratorTest )

set_property( TARGET ITADSPThirdOctaveFilterGeneratorTest PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP" )


add_executable( ITADSPSIMOVDLSourceInShoebox ITADSPSIMOVDLSourceInShoebox.cpp )
target_link_libraries( ITADSPSIMOVDLSourceInShoebox ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITADSPSIMOVDLSourceInShoebox )
vista_install( ITADSPSIMOVDLSourceInShoebox )
vista_create_default_info_file( ITADSPSIMOVDLSourceInShoebox )

set_property( TARGET ITADSPSIMOVDLSourceInShoebox PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP" )


add_executable( ITADSPThirdOctaveFilterbankTest ITADSPThirdOctaveFilterbankTest.cpp )
target_link_libraries( ITADSPThirdOctaveFilterbankTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITADSPThirdOctaveFilterbankTest )
vista_install( ITADSPThirdOctaveFilterbankTest )
vista_create_default_info_file( ITADSPThirdOctaveFilterbankTest )

set_property( TARGET ITADSPThirdOctaveFilterbankTest PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP" )


add_executable( ITASIMOVariableDelayLineBaseTest ITASIMOVariableDelayLineBaseTest.cpp )
target_link_libraries( ITASIMOVariableDelayLineBaseTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITASIMOVariableDelayLineBaseTest )
vista_install( ITASIMOVariableDelayLineBaseTest )
vista_create_default_info_file( ITASIMOVariableDelayLineBaseTest )

set_property( TARGET ITASIMOVariableDelayLineBaseTest PROPERTY FOLDER "ITACoreLibs/Tests/ITADSP" )


if( ITA_DSP_WITH_INTEL_MKL_SUPPORT )
	add_subdirectory( "mkl" )
endif( )

if( DSPFILTERS_FOUND OR TRUE )
	add_subdirectory( "dspfilters" )
endif( )

if( ITA_DSP_WITH_PURE_DATA OR TRUE )
	add_subdirectory( "pd" )
endif( )
