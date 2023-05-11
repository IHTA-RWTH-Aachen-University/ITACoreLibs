cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (
	ITABase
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
option (ITA_BASE_WITH_FASTMATH_IPP
		"Build with IPP implementation of fast math ops (requires license for redistribution)" OFF
)
option (ITA_BASE_WITH_FASTMATH_ASSEMBLER "Build with assembler implementation of fast math ops" OFF)
option (ITA_BASE_WITH_SNDFILE "Build with libsndfile to read/write audio samples for ITASampleFrame" ON)
option (ITA_BASE_WITH_SAMPLERATE "Build with libsamplerate to auto-convert between samplerates" ON)
option (ITA_BASE_WITH_OLD_ATOMICS "Build with old atomic code for non-C++11 compatible compilers" OFF)
option (ITA_BASE_WITH_REGULAR_EXPRESSIONS "Build with old regular expressions code for string manipulation" OFF)
option (ITA_BASE_WITH_CONFIG_OLD_IMPL
		"Build with old INI file configuration implementation (uses legacy regular expressions)" OFF
)
option (ITA_BASE_WITH_CONFIG_SIMPLE_INI "Build with new INI file configuration implementation (uses simpleINI lib)" ON)
option (
	ITA_BASE_WITH_OLD_RAVEN_OPS
	"Build with old ITAOps helper functions implementation (legacy code for RAVEN compatibility, adds GPL-licensed libs!)"
	OFF
)
option (ITA_BASE_WITH_TESTS "Build the tests for the library" OFF)
# ---END: Options---

# External libs
add_subdirectory (external_libs)

# Use source file handling as described in:
# https://crascit.com/2016/01/31/enhanced-source-file-handling-with-target_sources/

# Library
add_library (${PROJECT_NAME} "")
add_library (${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})
add_subdirectory ("include")
add_subdirectory ("src")

# Linking
target_link_libraries (
	${PROJECT_NAME}
	PRIVATE SndFile::sndfile SampleRate::samplerate Spline::spline
	PUBLIC vista::vista_base vista::vista_tools
)

if (ITA_BASE_WITH_REGULAR_EXPRESSIONS)
	target_link_libraries (${PROJECT_NAME} PRIVATE pcrecpp)
endif ()

option (ITA_BASE_WITH_JSON_SUPPORT "Build ITA Base with JSON support" ON)

if (ITA_BASE_WITH_JSON_SUPPORT)
	target_compile_definitions (${PROJECT_NAME} PUBLIC WITH_JSON_SUPPORT)
	target_link_libraries (${PROJECT_NAME} PRIVATE nlohmann_json::nlohmann_json)
endif ()

# Check for targets
if (ITA_BASE_WITH_OLD_RAVEN_OPS)
	if (NOT ITA_BASE_WITH_CONFIG_OLD_IMPL)
		message (
			FATAL_ERROR
				"ITABase old RAVEN ops requires regular expressions and old config implementation. Please activate."
		)
	endif ()
	if (NOT TARGET Spline::spline)
		message (FATAL_ERROR "ITABase old RAVEN ops requires SPLINE, which was not found. Please provide.")
	endif ()
endif ()

if (ITA_BASE_WITH_CONFIG_OLD_IMPL AND NOT ITA_BASE_WITH_CONFIG_SIMPLE_INI)
	if (NOT ITA_BASE_WITH_REGULAR_EXPRESSIONS)
		message (FATAL_ERROR "ITABase old config implementation requires regular expressions. Please activate.")
	endif ()
endif ()

# Definitions for Shared/Static
target_compile_definitions (${PROJECT_NAME} PUBLIC $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,ITA_BASE_EXPORT,ITA_BASE_STATIC>)
# Required compiler features
target_compile_features (${PROJECT_NAME} PUBLIC cxx_std_17)

# If build out of ITACoreLibs project, add parent folder "ITACoreLibs"
if (NOT CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	set_property (TARGET ${PROJECT_NAME} PROPERTY FOLDER "ITACoreLibs")
endif ()

# Organize sources in folders
GroupSourcesByFolder (${PROJECT_NAME})

target_add_instrumentation (${PROJECT_NAME})

# Install & export
packageProject (
	NAME ${PROJECT_NAME}
	VERSION ${PROJECT_VERSION}
	BINARY_DIR ${PROJECT_BINARY_DIR}
	INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include
	INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/ITABase
	DEPENDENCIES
		"sndfile;samplerate;spline;vista_base;vista_tools;$<IF:$<BOOL:${ITA_BASE_WITH_REGULAR_EXPRESSIONS}>,pcrecpp>"
	COMPATIBILITY ExactVersion
	NAMESPACE ${PROJECT_NAME}
	DISABLE_VERSION_SUFFIX YES
)

# Tests
if (ITA_BASE_WITH_TESTS)
	set (ITABASE_COMMON_BUILD TRUE)
	add_subdirectory (tests)
endif ()
