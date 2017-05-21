cmake_minimum_required( VERSION 2.8 )

project( ITAConvolutionTests )
list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )

vista_use_package( ITAConvolution REQUIRED FIND_DEPENDENCIES )

if( NOT ITA_CORE_LIBS_BUILD_STATIC )
	add_definitions( -DITA_BASE_STATIC -DITA_FFT_STATIC -DITA_CONVOLUTION_STATIC )
endif( )


add_executable( ITADirectConvolutionTest "ITADirectConvolutionTest.cpp" )
target_link_libraries( ITADirectConvolutionTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITADirectConvolutionTest )
vista_install( ITADirectConvolutionTest )
vista_create_default_info_file( ITADirectConvolutionTest )

set_property( TARGET ITADirectConvolutionTest PROPERTY FOLDER "ITACoreLibs/Tests/ITAConvolution" )


add_executable( ITAUniformPartitionedConvolutionTest "ITAUniformPartitionedConvolutionTest.cpp" )
target_link_libraries( ITAUniformPartitionedConvolutionTest ${VISTA_USE_PACKAGE_LIBRARIES} )

vista_configure_app( ITAUniformPartitionedConvolutionTest )
vista_install( ITAUniformPartitionedConvolutionTest )
vista_create_default_info_file( ITAUniformPartitionedConvolutionTest )

set_property( TARGET ITAUniformPartitionedConvolutionTest PROPERTY FOLDER "ITACoreLibs/Tests/ITAConvolution" )

if( ITA_CONVOLUTION_WITH_NUPCONV )
	add_subdirectory( "NUPConvolutionTest" )
endif( )
