cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

init_project ()

project (
	ITACTC
	VERSION 2025.0
	LANGUAGES CXX C
)

# ---Options---
option (ITA_CTC_WITH_DUAL_CTC "Build support for Crosstalk-Cancellation with arbitrary loudspeaker number and pose" OFF)
option (ITA_CTC_WITH_N_CTC "Build support for two-loudspeaker Crosstalk-Cancellation (deprecated)" ON)
option (ITA_CTC_WITH_QUAD_CTC "Build support for quad-loudspeaker Crosstalk-Cancellation (deprecated)" OFF)
option (ITA_CTC_NCTC_EXPORT_FILTER_TO_HARDDRIVE
		"Export HRIR input, intermediate results and final CTC filter set to harddrive (as multi-channel WAV files)"
		OFF
)
option (ITA_CTC_WITH_TESTS "Build the tests for the library" OFF)
# ---END: Options---

if (ITA_CTC_WITH_DUAL_CTC OR ITA_CTC_WITH_QUAD_CTC)
	message(SEND_ERROR "DUAL_CTC and QUAD_CTC still depend on vista and are not supported currently. Please use N_CTC instead.")
endif ()

# External libs
add_subdirectory (external_libs)

# Library
ihta_add_library (
	NAME ${PROJECT_NAME}
	SOURCES include/ITACTCDefinitions.h
	NAMESPACE ${PROJECT_NAME}
	INSTALL_INCLUDE_DIR ITACTC
	IDE_FOLDER "ITACoreLibs"
	OUT_LIB LIB_TARGET
)

# Additional source files
if (ITA_CTC_WITH_DUAL_CTC)
	target_sources (
		${LIB_TARGET} PRIVATE include/ITADualCTC.h include/ITADualCTCStreamFilter.h src/ITADualCTC.cpp
							  src/ITADualCTCStreamFilter.cpp
	)
endif ()
if (ITA_CTC_WITH_N_CTC)
	target_sources (
		${LIB_TARGET} PRIVATE include/ITANCTC.h include/ITANCTCStreamFilter.h src/ITANCTC.cpp
							  src/ITANCTCStreamFilter.cpp
	)
endif ()
if (ITA_CTC_WITH_QUAD_CTC)
	target_sources (
		${LIB_TARGET} PRIVATE include/ITAQuadCTC.h include/ITAQuadCTCStreamFilter.h src/ITAQuadCTC.cpp
							  src/ITAQuadCTCStreamFilter.cpp
	)
endif ()

# Linking
target_link_libraries (
	${LIB_TARGET} PUBLIC ITABase::ITABase ITAFFT::ITAFFT
	PRIVATE ITADataSources::ITADataSources DAFF
						  ITAConvolution::ITAConvolution DAFF
)

# ---Compile definitions---
if (ITA_CTC_NCTC_EXPORT_FILTER_TO_HARDDRIVE)
	target_compile_definitions (${LIB_TARGET} PRIVATE NCTC_EXPORT_FILTER_TO_HARDDRIVE)
endif ()

# Definitions for Shared/Static
target_compile_definitions (${LIB_TARGET} PUBLIC $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,ITA_CTC_EXPORT,ITA_CTC_STATIC>)
# ---END: Compile definitions---

# Install & export
packageProject (
	NAME ITACTC
	VERSION ${PROJECT_VERSION}
	BINARY_DIR ${PROJECT_BINARY_DIR}
	INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include
	INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/ITACTC
	DEPENDENCIES "ITABase;ITAFFT;ITADataSources;DAFF;ITAConvolution"
	COMPATIBILITY ExactVersion
	NAMESPACE ${PROJECT_NAME}
	DISABLE_VERSION_SUFFIX YES
)

# Tests
if (ITA_CTC_WITH_TESTS)
	add_subdirectory (tests)
endif ()
