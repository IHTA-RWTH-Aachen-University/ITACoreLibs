cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (
	ITAFFT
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
option (ITA_FFT_WITH_FFTW3
		"Build with FFTW3 for fast fourier transforms (will force the ITA libraries to select the GNU GPL license)" ON
)
option (ITA_FFT_WITH_INTEL_MKL10 "Build with Intel MKL for fast fourier transforms" OFF)
option (ITA_FFT_WITH_INTEL_TBB "Build with Intel TBB for fast fourier transforms" OFF)
option (ITA_FFT_WITH_FFTS "Build with FFTS for fast fourier transforms" OFF)
option (ITA_FFT_WITH_TESTS "Build the tests for the library" OFF)

if (NOT ITA_FFT_WITH_FFTW3
	AND NOT ITA_FFT_WITH_INTEL_MKL10
	AND NOT ITA_FFT_WITH_INTEL_TBB
	AND NOT ITA_FFT_WITH_FFTS
)
	message (FATAL_ERROR "No FFT implementation chosen for ITAFFT library")
endif ()
# ---END: Options---

# External libs
add_subdirectory (external_libs)

# Library
add_library (
	${PROJECT_NAME}
	include/ITAFFT.h
	include/ITAFFTDefinitions.h
	include/ITAFFTUtils.h
	src/ITAFFT.cpp
	src/ITAFFTBackend.h
	src/ITAFFTFactory.h
	src/ITAFFTRealization.h
	src/ITAFFTUtils.cpp
)
add_library (${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

# Set include directory for library
target_include_directories (
	${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
						   $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/ITAFFT>
)

# Linking
target_link_libraries (${PROJECT_NAME} PUBLIC ITABase::ITABase)

# ---Optional source files and linking---
if (ITA_FFT_WITH_FFTW3)
	target_sources (${PROJECT_NAME} PRIVATE src/FFTW3Backend.h src/FFTW3Backend.cpp)

	target_compile_definitions (${PROJECT_NAME} PRIVATE ITAFFT_WITH_FFTW3)

	target_link_libraries (${PROJECT_NAME} PRIVATE fftw3f)
endif ()

if (ITA_FFT_WITH_INTEL_MKL10)
	target_sources (${PROJECT_NAME} PRIVATE src/MKL10Backend.h src/MKL10Backend.cpp)

	target_compile_definitions (${PROJECT_NAME} PRIVATE ITAFFT_WITH_MKL10)
endif ()
# ---END: Optional source files and linking---

# Definitions for Shared/Static
target_compile_definitions (${PROJECT_NAME} PUBLIC $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,ITA_FFT_EXPORT,ITA_FFT_STATIC>)
# Required compiler features
target_compile_features (${PROJECT_NAME} PUBLIC cxx_std_11)

# If build out of ITACoreLibs project, add parent folder "ITACoreLibs"
if (NOT CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	set_property (TARGET ITAFFT PROPERTY FOLDER "ITACoreLibs")
endif ()

# Selective license
if (ITA_FFT_WITH_FFTW3)

	if (CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
		# Take care of license here
		message (
			"FFTW3 requires copying under the terms of the GNU General Public License. This license includes a copyleft and may require your source code to be published under the same terms. Please respect the license agreements. Will include the GNU GPL COPYING file into distribution."
		)

		set (SELECTED_LICENSE "GNU General Public License")
		set (GPL_DEPENDENCIES "FFTW3")
		configure_file (COPYING.proto ${CMAKE_CURRENT_BINARY_DIR}/COPYING @ONLY)
		install (FILES ${CMAKE_CURRENT_BINARY_DIR}/COPYING DESTINATION .)
	else ()
		# Pass it on to parent
		set (
			ITA_SELECTIVE_LICENSE_DEPENDENCY_GPL
			ON
			PARENT_SCOPE
		)
	endif ()
else ()
	set (ITA_SELECTIVE_LICENSE_DEPENDENCY_GPL OFF)
endif ()

# Organize sources in folders
GroupSourcesByFolder (${PROJECT_NAME})

# Install & export
packageProject (
	NAME ${PROJECT_NAME}
	VERSION ${PROJECT_VERSION}
	BINARY_DIR ${PROJECT_BINARY_DIR}
	INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include
	INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/ITAFFT
	DEPENDENCIES "ITABase;fftw3f"
	COMPATIBILITY ExactVersion
	NAMESPACE ${PROJECT_NAME}
	DISABLE_VERSION_SUFFIX YES
)

# Tests
if (ITA_FFT_WITH_TESTS)
	add_subdirectory (tests)
endif ()
