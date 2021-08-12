cmake_minimum_required (VERSION 3.14 FATAL_ERROR)

project (
	ITABase
	VERSION 2020.0
	LANGUAGES CXX
)

include (GNUInstallDirs)
include (CMakeDependentOption)
include (CMakePackageConfigHelpers)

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
option (
	ITA_BASE_WITH_OLD_RAVEN_OPS
	"Build with old ITAOps helper functions implementation (legacy code for RAVEN compatibility, adds GPL-licensed libs!)"
	OFF
)

add_subdirectory (external_libs)

# Use source file handling as described in:
# https://crascit.com/2016/01/31/enhanced-source-file-handling-with-target_sources/

add_library (${PROJECT_NAME} "")
add_library (${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

add_subdirectory ("include")
add_subdirectory ("src")

target_link_libraries (
	${PROJECT_NAME} PRIVATE SndFile::sndfile SampleRate::samplerate Spline::spline vista::vista_base vista::vista_tools
)

if (ITA_BASE_WITH_REGULAR_EXPRESSIONS)
	CPMAddPackage (
		NAME pcre
		URL https://sourceforge.net/projects/pcre/files/pcre/8.45/pcre-8.45.tar.bz2
		OPTIONS "PCRE_BUILD_PCREGREP OFF" "PCRE_BUILD_TESTS OFF" "PCRE_SHOW_REPORT OFF"
	)

	if (pcre_ADDED)
		set_property (TARGET pcre PROPERTY FOLDER "external_libs")
		set_property (TARGET pcrecpp PROPERTY FOLDER "external_libs")
		set_property (TARGET pcreposix PROPERTY FOLDER "external_libs")
	endif ()

	target_link_libraries (${PROJECT_NAME} PRIVATE pcrecpp)

	packageProject (
		NAME pcre
		VERSION 8.45
		BINARY_DIR ${PROJECT_BINARY_DIR}
		INCLUDE_DIR ${pcre_SOURCE_DIR}
		INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
		NAMESPACE pcre
		DISABLE_VERSION_SUFFIX YES
	)

	packageProject (
		NAME pcrecpp
		VERSION 8.45
		BINARY_DIR ${PROJECT_BINARY_DIR}
		INCLUDE_DIR ${pcre_SOURCE_DIR}
		INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
		NAMESPACE pcre
		DISABLE_VERSION_SUFFIX YES
	)

endif ()

option (ITA_BASE_WITH_JSON_SUPPORT OFF "Build ITA Base with JSON support")

if (ITA_BASE_WITH_JSON_SUPPORT)
	add_definitions (-DWITH_JSON_SUPPORT)
endif ()

if (ITA_BASE_WITH_OLD_RAVEN_OPS)
	if (NOT ITA_BASE_WITH_CONFIG_OLD_IMPL)
		message (
			FATAL_ERROR
				"ITABase old RAVEN ops requires regular expressions and old config implementation. Please activate."
		)
	endif ()
	if (TARGET Spline::spline)
		message (FATAL_ERROR "ITABase old RAVEN ops requires SPLINE, which was not found. Please provide.")
	endif ()
endif ()

if (ITA_BASE_WITH_CONFIG_OLD_IMPL AND NOT ITA_BASE_WITH_CONFIG_SIMPLE_INI)
	if (NOT ITA_BASE_WITH_REGULAR_EXPRESSIONS)
		message (FATAL_ERROR "ITABase old config implementation requires regular expressions. Please activate.")
	endif ()
endif ()

target_compile_definitions (${PROJECT_NAME} PRIVATE $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,ITA_BASE_EXPORT,ITA_BASE_STATIC>)

target_compile_features (${PROJECT_NAME} PUBLIC cxx_std_11)

# install & export
cmake_dependent_option (
	ITABASE_INSTALL "Enable generation of ITABase install targets" ON "CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR"
	OFF
)

packageProject (
	NAME ${PROJECT_NAME}
	VERSION ${PROJECT_VERSION}
	BINARY_DIR ${PROJECT_BINARY_DIR}
	INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include
	INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
	DEPENDENCIES
		"sndfile;samplerate;spline;vista_base;vista_tools;$<IF:$<BOOL:${ITA_BASE_WITH_REGULAR_EXPRESSIONS}>,pcrecpp>"
	NAMESPACE ${PROJECT_NAME}
	DISABLE_VERSION_SUFFIX YES
)

# tests
if (ITA_CORE_LIBS_WITH_TESTS)
	set (ITABASE_COMMON_BUILD TRUE)
	add_subdirectory ("${CMAKE_CURRENT_SOURCE_DIR}/tests")
endif ()
