cmake_minimum_required( VERSION 2.8 )

project( ITABaseTests )
list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )


vista_use_package( ITABase REQUIRED FIND_DEPENDENCIES )

add_executable( ITAStringUtilsTest ITAStringUtilsTest.cpp )
target_link_libraries( ITAStringUtilsTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITAStringUtilsTest )
vista_install( ITAStringUtilsTest )
vista_create_default_info_file( ITAStringUtilsTest )

set_property( TARGET ITAStringUtilsTest PROPERTY FOLDER "ITACoreLibs/Tests/ITABase" )


add_executable( ConfigUtilsTest ConfigUtilsTest.cpp )
target_link_libraries( ConfigUtilsTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ConfigUtilsTest )
vista_install( ConfigUtilsTest )
vista_create_default_info_file( ConfigUtilsTest )

set_property( TARGET ConfigUtilsTest PROPERTY FOLDER "ITACoreLibs/Tests/ITABase" )

add_executable( AttenuationISO9613Test AttenuationISO9613Test.cpp )
target_link_libraries( AttenuationISO9613Test ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( AttenuationISO9613Test )
vista_install( AttenuationISO9613Test )
vista_create_default_info_file( AttenuationISO9613Test )

set_property( TARGET AttenuationISO9613Test PROPERTY FOLDER "ITACoreLibs/Tests/ITABase" )


add_executable( ITABaseSampleBufferTest ITABaseSampleBufferTest.cpp )
target_link_libraries( ITABaseSampleBufferTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITABaseSampleBufferTest )
vista_install( ITABaseSampleBufferTest )
vista_create_default_info_file( ITABaseSampleBufferTest )

set_property( TARGET ITABaseSampleBufferTest PROPERTY FOLDER "ITACoreLibs/Tests/ITABase" )


if( ITA_BASE_WITH_SNDFILE )

	add_executable( ITABaseSampleFrameTest ITABaseSampleFrameTest.cpp )
	target_link_libraries( ITABaseSampleFrameTest ${VISTA_USE_PACKAGE_LIBRARIES} )

	vista_configure_app( ITABaseSampleFrameTest )
	vista_install( ITABaseSampleFrameTest )
	vista_create_default_info_file( ITABaseSampleFrameTest )

	set_property( TARGET ITABaseSampleFrameTest PROPERTY FOLDER "ITACoreLibs/Tests/ITABase" )
	
endif( )


if( ITA_BASE_WITH_SAMPLERATE )

	add_executable( ITABaseAudioSampleTest ITABaseAudioSampleTest.cpp )
	target_link_libraries( ITABaseAudioSampleTest ${VISTA_USE_PACKAGE_LIBRARIES} )

	vista_configure_app( ITABaseAudioSampleTest )
	vista_install( ITABaseAudioSampleTest )
	vista_create_default_info_file( ITABaseAudioSampleTest )

	set_property( TARGET ITABaseAudioSampleTest PROPERTY FOLDER "ITACoreLibs/Tests/ITABase" )
	
endif( )


add_executable( ITABaseSpectrumTests ITABaseSpectrumTests.cpp )
target_link_libraries( ITABaseSpectrumTests ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITABaseSpectrumTests )
vista_install( ITABaseSpectrumTests )
vista_create_default_info_file( ITABaseSpectrumTests )

set_property( TARGET ITABaseSpectrumTests PROPERTY FOLDER "ITACoreLibs/Tests/ITABase" )


add_executable( SplineTest SplineTest.cpp )
target_link_libraries( SplineTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( SplineTest )
vista_install( SplineTest )
vista_create_default_info_file( SplineTest )

set_property( TARGET SplineTest PROPERTY FOLDER "ITACoreLibs/Tests/ITABase" )


add_executable( NumericUtilsTest NumericUtilsTest.cpp )
target_link_libraries( NumericUtilsTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( NumericUtilsTest )
vista_install( NumericUtilsTest )
vista_create_default_info_file( NumericUtilsTest )

set_property( TARGET NumericUtilsTest PROPERTY FOLDER "ITACoreLibs/Tests/ITABase" )


add_executable( TriangulationTest TriangulationTest.cpp )
target_link_libraries( TriangulationTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( TriangulationTest )
vista_install( TriangulationTest )
vista_create_default_info_file( TriangulationTest )

set_property( TARGET TriangulationTest PROPERTY FOLDER "ITACoreLibs/Tests/ITABase" )


add_subdirectory( "VistaTests" )
