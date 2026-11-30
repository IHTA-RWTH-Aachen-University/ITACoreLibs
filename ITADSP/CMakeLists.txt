cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

init_project ()

project (
	ITADSP
	VERSION 2025.0
	LANGUAGES CXX C
)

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
ihta_add_library (
	NAME ${PROJECT_NAME}
	SOURCES include/ITADSP/PD/JetEngine.h
			include/ITADSP/ThirdOctaveFilterbank/IIRBurg.h
			include/ITADSPDefinitions.h
			include/ITASIMOVariableDelayLine.h
			include/ITASIMOVariableDelayLineBase.h
			include/ITAStatefulSmoothedGain.h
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
			src/ITAStatefulSmoothedGain.cpp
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
	NAMESPACE ${PROJECT_NAME}
	INSTALL_INCLUDE_DIR ITADSP
	IDE_FOLDER "ITACoreLibs"
	OUT_LIB LIB_TARGET
	OUT_TEST TEST_TARGET
	TEST_SOURCES
		tests/UnitTest/test_utils.h
		tests/UnitTest/ita_dsp_unit_test_stateful_smoothed_gain.cpp
		tests/UnitTest/ita_dsp_unit_test_fading_functions.cpp
		tests/UnitTest/ita_dsp_unit_test_filter_bank.cpp
		tests/UnitTest/ita_dsp_unit_test_biquad.cpp
	ADD_UNIT_TEST ${ITA_DSP_WITH_TESTS}
)
# Linking
target_link_libraries (
	${LIB_TARGET}
	PUBLIC ITABase::ITABase ITAFFT::ITAFFT ITAConvolution::ITAConvolution DSPFilters
	PRIVATE Spline::spline TBB::tbb
)
if (ITA_DSP_WITH_JSON_SUPPORT)
	target_link_libraries (${LIB_TARGET} PRIVATE nlohmann_json::nlohmann_json)
	target_compile_definitions (${LIB_TARGET} PUBLIC WITH_JSON_SUPPORT)
endif ()

# Definitions for Shared/Static
target_compile_definitions (${LIB_TARGET} PUBLIC $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,ITA_DSP_EXPORT,ITA_DSP_STATIC>)

if (ITA_DSP_WITH_TESTS)
	target_compile_definitions (
		${TEST_TARGET} PRIVATE ITADSP_TEST_RESOURCE_DIR="${CMAKE_CURRENT_LIST_DIR}/tests/UnitTest/resources"
	)
endif ()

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
