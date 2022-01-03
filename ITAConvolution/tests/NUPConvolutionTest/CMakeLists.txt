cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (ITANUPConvolutionTests)

# ######################################################################################################################

add_executable (NUPFSegTest NUPFSegTest.cpp)
target_link_libraries (NUPFSegTest ITAConvolution::ITAConvolution)

set_property (TARGET NUPFSegTest PROPERTY FOLDER "Tests/ITAConvolution/NUP")
set_property (TARGET NUPFSegTest PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

install (TARGETS NUPFSegTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################

add_executable (NUPTest "NUPTest.cpp")
target_link_libraries (NUPTest ITAConvolution::ITAConvolution)

set_property (TARGET NUPTest PROPERTY FOLDER "Tests/ITAConvolution/NUP")
set_property (TARGET NUPTest PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

install (TARGETS NUPTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################

if (ITA_CONVOLUTION_NUPCONV_WITH_PERFORMANCE_LOGGER)

	add_executable (NUPCPPTest NUPCPPTest.cpp)
	target_link_libraries (NUPCPPTest ITAConvolution::ITAConvolution)

	set_property (TARGET NUPCPPTest PROPERTY FOLDER "Tests/ITAConvolution/NUP")
	set_property (TARGET NUPCPPTest PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

	install (TARGETS NUPCPPTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

	# ##################################################################################################################

	add_executable (NUPConvPerformanceProvileView NUPConvPerformanceProvileView.cpp)
	target_link_libraries (NUPConvPerformanceProvileView ITAConvolution::ITAConvolution)

	set_property (TARGET NUPConvPerformanceProvileView PROPERTY FOLDER "Tests/ITAConvolution/NUP")
	set_property (
		TARGET NUPConvPerformanceProvileView PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
	)

	install (TARGETS NUPConvPerformanceProvileView RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

endif ()
