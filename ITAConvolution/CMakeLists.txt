cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (
	ITAConvolution
	VERSION 2022.0
	LANGUAGES CXX C
)

set (CMAKE_DEBUG_POSTFIX "-d")

if (NOT DEFINED CMAKE_RUNTIME_OUTPUT_DIRECTORY AND WIN32)
	set (CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/bin)
	set (CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/lib)
	set (CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/lib)
endif ()

# Organize targest in folders in Visual Studio
if (CMAKE_GENERATOR MATCHES "Visual Studio")
	set_property (GLOBAL PROPERTY USE_FOLDERS ON)
endif ()

# ---Options---
option (ITA_CONVOLUTION_UPCONV_WITH_POWER_SAVER
		"Use power saving mode for uniform partitioned convolution (do not convolve blocks with zeros)" ON
)
option (ITA_CONVOLUTION_WITH_NUPCONV "Build with non-uniform partitioned convolution engine" OFF)
option (ITA_CONVOLUTION_NUPCONV_WITH_PERFORMANCE_LOGGER
		"Include performance logger for non-uniform partitioned convolution" OFF
)
option (ITA_CONVOLUTION_NUPCONV_WITH_XML_READER
		"Include XML read/write file format for non-uniform partitioned convolution filter segmentation" OFF
)
option (ITA_CONVOLUTION_WITH_BENCHMARKS "Build the benchmarks for the library" OFF)
option (ITA_CONVOLUTION_WITH_PROFILERS "Build the profiling application for the library" OFF)
option (ITA_CONVOLUTION_WITH_APPS "Build the applications of the library" OFF)
option (ITA_CONVOLUTION_WITH_TESTS "Build the tests for the library" OFF)

if (ITA_CONVOLUTION_NUPCONV_WITH_PERFORMANCE_LOGGER OR ITA_CONVOLUTION_NUPCONV_WITH_XML_READER)
	message (FATAL_ERROR "Performance logger is deprecated, as the XML library cannot be found.")
endif ()
# ---END: Options---

# External libs
add_subdirectory (external_libs)

# Library
add_library (
	${PROJECT_NAME}
	include/ITAUPConvolution.h
	include/ITAUPFilter.h
	include/ITAUPFilterPool.h
	include/ITAUPTrigger.h
	include/ITADirectConvolution.h
	include/ITAConvolutionDefinitions.h
	src/ITAUPConvolution.cpp
	src/ITAUPFilter.cpp
	src/ITAUPFilterPool.cpp
	src/ITADirectConvolution.cpp
	src/ITADirectConvolutionImpl.cpp
	src/ITADirectConvolutionImpl.h
)
add_library (${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

# Additional source files
if (ITA_CONVOLUTION_WITH_NUPCONV)
	target_sources (
		${PROJECT_NAME}
		PRIVATE include/ITANUPConvolution.h
				include/ITANUPFilter.h
				src/ITADirectConvolution.cpp
				src/ITADirectConvolutionImpl.cpp
				src/ITADirectConvolutionImpl.h
				src/ITANUPCEventLog.cpp
				src/ITANUPCEventLog.h
				src/ITANUPCFade.cpp
				src/ITANUPCFade.h
				src/ITANUPCFilterSegmentation.cpp
				src/ITANUPCFilterSegmentation.h
				src/ITANUPCHelpers.cpp
				src/ITANUPCHelpers.h
				src/ITANUPCInputBuffer1.cpp
				src/ITANUPCInputBuffer1.h
				src/ITANUPCOutputBuffer.cpp
				src/ITANUPCOutputBuffer.h
				src/ITANUPCPerformanceProfile.cpp
				src/ITANUPCPerformanceProfile.h
				src/ITANUPCStage.cpp
				src/ITANUPCStage.h
				src/ITANUPCStageInfo.h
				src/ITANUPCStageStatistic.h
				src/ITANUPCTask.cpp
				src/ITANUPCTask.h
				src/ITANUPCTaskQueue.cpp
				src/ITANUPCTaskQueue.h
				src/ITANUPCUFilter.cpp
				src/ITANUPCUFilter.h
				src/ITANUPCUFilterPool.cpp
				src/ITANUPCUFilterPool.h
				src/ITANUPCUtils.cpp
				src/ITANUPCUtils.h
				src/ITANUPConvolution.cpp
				src/ITANUPConvolutionImpl.cpp
				src/ITANUPConvolutionImpl.h
				src/ITANUPFilterComponent.h
				src/ITANUPFilterImpl.h
				src/ITANUPartitioningScheme.cpp
				src/ITANUPartitioningScheme.h
				src/ITAUPConvolution.cpp
				src/ITAUPFilter.cpp
				src/ITAUPFilterPool.cpp
	)

	if (ITA_CONVOLUTION_NUPCONV_WITH_PERFORMANCE_LOGGER)
		target_compile_definitions (${PROJECT_NAME} PRIVATE ITA_CONVOLUTION_NUPCONV_WITH_PERFORMANCE_LOGGER)
	endif ()

	if (ITA_CONVOLUTION_NUPCONV_WITH_XML_READER)
		target_compile_definitions (${PROJECT_NAME} PRIVATE ITA_CONVOLUTION_NUPCONV_WITH_XML_READER)
	endif ()
endif ()

# Set include directory for library
target_include_directories (
	${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
						   $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/ITAConvolution>
)

# Linking
target_link_libraries (${PROJECT_NAME} PUBLIC ITABase::ITABase ITAFFT::ITAFFT TBB::tbb)

# Definitions for Shared/Static
target_compile_definitions (
	${PROJECT_NAME} PUBLIC $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,ITA_CONVOLUTION_EXPORT,ITA_CONVOLUTION_STATIC>
)
# Required compiler features
target_compile_features (${PROJECT_NAME} PUBLIC cxx_std_17)

# If build out of ITACoreLibs project, add parent folder "ITACoreLibs"
if (NOT CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	set_property (TARGET ${PROJECT_NAME} PROPERTY FOLDER "ITACoreLibs")
endif ()

# Organize sources in folders
GroupSourcesByFolder (${PROJECT_NAME})

# Install & export
packageProject (
	NAME ${PROJECT_NAME}
	VERSION ${PROJECT_VERSION}
	BINARY_DIR ${PROJECT_BINARY_DIR}
	INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include
	INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/ITAConvolution
	DEPENDENCIES "ITABase;ITAFFT;TBB"
	COMPATIBILITY ExactVersion
	NAMESPACE ${PROJECT_NAME}
	DISABLE_VERSION_SUFFIX YES
)

# Benchmarks
if (ITA_CONVOLUTION_WITH_BENCHMARKS)
	add_subdirectory (benchmarks)
endif ()

# Profiler
if (ITA_CONVOLUTION_WITH_PROFILERS
	AND ITA_CONVOLUTION_NUPCONV_WITH_PERFORMANCE_LOGGER
	AND ITA_CONVOLUTION_WITH_NUPCONV
)
	add_subdirectory (profilers)
endif ()

# Apps
if (ITA_CONVOLUTION_WITH_APPS)
	add_subdirectory (apps)
endif ()

# Tests
if (ITA_CONVOLUTION_WITH_TESTS)
	add_subdirectory (tests)
endif ()
