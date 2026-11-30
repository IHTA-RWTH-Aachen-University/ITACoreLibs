cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (ITAConvolutionTests)

# ######################################################################################################################

add_executable (ITADirectConvolutionTest ITADirectConvolutionTest.cpp)
target_link_libraries (ITADirectConvolutionTest ITAConvolution::ITAConvolution)

set_property (TARGET ITADirectConvolutionTest PROPERTY FOLDER "Tests/ITAConvolution")
set_property (TARGET ITADirectConvolutionTest PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

install (TARGETS ITADirectConvolutionTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################

add_executable (ITAUniformPartitionedConvolutionTest ITAUniformPartitionedConvolutionTest.cpp)
target_link_libraries (ITAUniformPartitionedConvolutionTest ITAConvolution::ITAConvolution)

set_property (TARGET ITAUniformPartitionedConvolutionTest PROPERTY FOLDER "Tests/ITAConvolution")
set_property (
	TARGET ITAUniformPartitionedConvolutionTest PROPERTY VS_DEBUGGER_WORKING_DIRECTORY
														 ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)

install (TARGETS ITAUniformPartitionedConvolutionTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################

if (ITA_CONVOLUTION_WITH_NUPCONV)
	add_subdirectory (NUPConvolutionTest)
endif ()
