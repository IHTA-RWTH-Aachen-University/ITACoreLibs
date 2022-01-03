cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (
	ITACTC
	VERSION 2020.0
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
option (ITA_CTC_WITH_DUAL_CTC "Build support for Crosstalk-Cancellation with arbitrary loudspeaker number and pose" OFF)
option (ITA_CTC_WITH_N_CTC "Build support for two-loudspeaker Crosstalk-Cancellation (deprecated)" ON)
option (ITA_CTC_WITH_QUAD_CTC "Build support for quad-loudspeaker Crosstalk-Cancellation (deprecated)" OFF)
option (ITA_CTC_NCTC_EXPORT_FILTER_TO_HARDDRIVE
		"Export HRIR input, intermediate results and final CTC filter set to harddrive (as multi-channel WAV files)"
		OFF
)
option (ITA_CTC_WITH_TESTS "Build the tests for the library" OFF)
# ---END: Options---

# External libs
add_subdirectory (external_libs)

# Library
add_library (${PROJECT_NAME} include/ITACTCDefinitions.h)
add_library (${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

# Additional source files
if (ITA_CTC_WITH_DUAL_CTC)
	target_sources (
		${PROJECT_NAME} PRIVATE include/ITADualCTC.h include/ITADualCTCStreamFilter.h src/ITADualCTC.cpp
								src/ITADualCTCStreamFilter.cpp
	)
endif ()
if (ITA_CTC_WITH_N_CTC)
	target_sources (
		${PROJECT_NAME} PRIVATE include/ITANCTC.h include/ITANCTCStreamFilter.h src/ITANCTC.cpp
								src/ITANCTCStreamFilter.cpp
	)
endif ()
if (ITA_CTC_WITH_QUAD_CTC)
	target_sources (
		${PROJECT_NAME} PRIVATE include/ITAQuadCTC.h include/ITAQuadCTCStreamFilter.h src/ITAQuadCTC.cpp
								src/ITAQuadCTCStreamFilter.cpp
	)
endif ()

# Set include directory for library
target_include_directories (
	${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
						   $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/ITACTC>
)

# Linking
target_link_libraries (
	${PROJECT_NAME} PRIVATE ITABase::ITABase ITAFFT::ITAFFT ITADataSources::ITADataSources DAFF
							ITAConvolution::ITAConvolution DAFF
)

# ---Compile definitions---
if (ITA_CTC_NCTC_EXPORT_FILTER_TO_HARDDRIVE)
	target_compile_definitions (${PROJECT_NAME} PRIVATE NCTC_EXPORT_FILTER_TO_HARDDRIVE)
endif ()

# Definitions for Shared/Static
target_compile_definitions (${PROJECT_NAME} PUBLIC $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,ITA_CTC_EXPORT,ITA_CTC_STATIC>)
# Required compiler features
target_compile_features (${PROJECT_NAME} PUBLIC cxx_std_11)
# ---END: Compile definitions---

# If build out of ITACoreLibs project, add parent folder "ITACoreLibs"
if (NOT CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	set_property (TARGET ${PROJECT_NAME} PROPERTY FOLDER "ITACoreLibs")
endif ()

# Organize sources in folders
GroupSourcesByFolder (${PROJECT_NAME})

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
