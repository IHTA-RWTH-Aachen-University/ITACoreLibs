cmake_minimum_required (VERSION 3.14 FATAL_ERROR)

project (ITAConvolutionTests)

# ######################################################################################################################

add_executable (ITADirectConvolutionTest ITADirectConvolutionTest.cpp)
target_link_libraries (ITADirectConvolutionTest ITAConvolution::ITAConvolution)

set_property (TARGET ITADirectConvolutionTest PROPERTY FOLDER "Tests/ITAConvolution")

install (TARGETS ITADirectConvolutionTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################

add_executable (ITAUniformPartitionedConvolutionTest ITAUniformPartitionedConvolutionTest.cpp)
target_link_libraries (ITAUniformPartitionedConvolutionTest ITAConvolution::ITAConvolution)

set_property (TARGET ITAUniformPartitionedConvolutionTest PROPERTY FOLDER "Tests/ITAConvolution")

install (TARGETS ITAUniformPartitionedConvolutionTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################

if (ITA_CONVOLUTION_WITH_NUPCONV)
	add_subdirectory (NUPConvolutionTest)
endif ()
