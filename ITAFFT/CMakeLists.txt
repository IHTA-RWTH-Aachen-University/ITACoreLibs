cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

init_project ()

project (
	ITAFFT
	VERSION 2023.0
	LANGUAGES CXX C
)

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
ihta_add_library (
	NAME ${PROJECT_NAME}
	SOURCES include/ITAFFT.h
			include/ITAFFTDefinitions.h
			include/ITAFFTUtils.h
			src/ITAFFT.cpp
			src/ITAFFTBackend.h
			src/ITAFFTFactory.h
			src/ITAFFTRealization.h
			src/ITAFFTUtils.cpp
	NAMESPACE ${PROJECT_NAME}
	INSTALL_INCLUDE_DIR ITAFFT
	IDE_FOLDER "ITACoreLibs"
	OUT_LIB LIB_TARGET
)

# Linking
target_link_libraries (${LIB_TARGET} PUBLIC ITABase::ITABase)

# ---Optional source files and linking---
if (ITA_FFT_WITH_FFTW3)
	target_sources (${LIB_TARGET} PRIVATE src/FFTW3Backend.h src/FFTW3Backend.cpp)

	target_compile_definitions (${LIB_TARGET} PRIVATE ITAFFT_WITH_FFTW3)

	target_link_libraries (${LIB_TARGET} PRIVATE fftw3f)
endif ()

if (ITA_FFT_WITH_INTEL_MKL10)
	target_sources (${LIB_TARGET} PRIVATE src/MKL10Backend.h src/MKL10Backend.cpp)

	target_compile_definitions (${LIB_TARGET} PRIVATE ITAFFT_WITH_MKL10)
endif ()
# ---END: Optional source files and linking---

# Definitions for Shared/Static
target_compile_definitions (${LIB_TARGET} PUBLIC $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,ITA_FFT_EXPORT,ITA_FFT_STATIC>)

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
