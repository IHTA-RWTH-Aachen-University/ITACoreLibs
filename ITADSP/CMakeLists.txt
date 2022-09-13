cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (
	ITADSP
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

include (CMakeDependentOption)

# ---Options---
option (ITA_DSP_WITH_JSON_SUPPORT "Build ITA DSP with JSON support" OFF)
option (ITA_DSP_WITH_BENCHMARKS "Build the benchmarks of the library" OFF)
option (ITA_DSP_WITH_TESTS "Build the tests for the library" OFF)

# find_package (mkl)
cmake_dependent_option (ITA_DSP_WITH_INTEL_MKL_SUPPORT "Build ITA DSP with Intel MKL support" OFF "${mkl_FOUND}" OFF)

if (ITA_DSP_WITH_INTEL_MKL_SUPPORT)
	message (WARNING "MKL support may be obsolete. However, this is not determined yet.")
endif ()
# ---END: Options---

# External libs
add_subdirectory (external_libs)

# Check if ITABase has JSON support, as the preprocessor define propergates through to ITADSP we have to check if its
# set, so ITADSP also links angisnt nlohmann::json
get_target_property (JSON_CHECK ITABase::ITABase COMPILE_DEFINITIONS)
if ("WITH_JSON_SUPPORT" IN_LIST JSON_CHECK AND NOT ITA_DSP_WITH_JSON_SUPPORT)
	message (
		WARNING
			"ITABase is being build wiht JSON support, enabling it for ITADSP as well.\nConsider enabling 'ITA_DSP_WITH_JSON_SUPPORT' to surppess this warning"
	)
	set (
		ITA_DSP_WITH_JSON_SUPPORT
		ON
		CACHE BOOL "Build ITA DSP with JSON support" FORCE
	)
endif ()

# Library
add_library (
	${PROJECT_NAME}
	include/ITADSP/PD/JetEngine.h
	include/ITADSP/ThirdOctaveFilterbank/IIRBurg.h
	include/ITADSPDefinitions.h
	include/ITASIMOVariableDelayLine.h
	include/ITASIMOVariableDelayLineBase.h
	include/ITAVariableDelayLine.h
	include/ITAVariableDelayLineConfig.h
	include/ITABiquad.h
	include/ITAIIRFilterGenerator.h
	include/ITAIIRFilterEngine.h
	include/ITAIIRUtils.h
	include/ITAIIRCoefficients.h
	include/ITAThirdOctaveFilterbank.h
	include/ITAThirdOctaveFilterbankFIR.h
	include/ITAThirdOctaveFilterbankIIR.h
	include/ITAThirdOctaveFIRFilterGenerator.h
	src/ITADSP/PD/JetEngine.cpp
	src/ITADSP/ThirdOctaveFilterbank/IIRBurg.cpp
	src/ITASIMOVariableDelayLine.cpp
	src/ITASIMOVariableDelayLineBase.cpp
	src/ITABiquad.cpp
	src/ITAIIRUtils.cpp
	src/ITAIIRFilterGenerator.cpp
	src/ITAIIRFilterEngine.cpp
	src/ITAThirdOctaveFilterbank.cpp
	src/ITAThirdOctaveFilterbankIIR.cpp
	src/ITAThirdOctaveFilterbankFIR.cpp
	src/ITAThirdOctaveFIRFilterGenerator.cpp
	src/ITAThirdOctaveFilterbankIIRCoefficients.h
	src/ITAVariableDelayLine.cpp
)
add_library (${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

# Set include directory for library
target_include_directories (
	${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
						   $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/ITADSP>
)

# Linking
target_link_libraries (
	${PROJECT_NAME}
	PUBLIC ITABase::ITABase ITAFFT::ITAFFT ITAConvolution::ITAConvolution DSPFilters
	PRIVATE Spline::spline TBB::tbb
)
if (ITA_DSP_WITH_JSON_SUPPORT)
	target_link_libraries (${PROJECT_NAME} PRIVATE nlohmann_json::nlohmann_json)
	target_compile_definitions (${PROJECT_NAME} PUBLIC WITH_JSON_SUPPORT)
endif ()

# Definitions for Shared/Static
target_compile_definitions (${PROJECT_NAME} PUBLIC $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,ITA_DSP_EXPORT,ITA_DSP_STATIC>)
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
	INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/ITADSP
	DEPENDENCIES "ITABase;ITAFFT;TBB;ITAConvolution;spline;DSPFilters"
	COMPATIBILITY ExactVersion
	NAMESPACE ${PROJECT_NAME}
	DISABLE_VERSION_SUFFIX YES
)

# Tests
if (ITA_DSP_WITH_TESTS)
	add_subdirectory (tests)
endif ()

# Benchmarks
if (ITA_DSP_WITH_BENCHMARKS)
	add_subdirectory (benchmarks)
endif ()
