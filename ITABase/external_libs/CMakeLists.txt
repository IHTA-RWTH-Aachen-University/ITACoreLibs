CPMAddPackage (
	NAME Format.cmake
	VERSION 1.7.2
	GITHUB_REPOSITORY TheLartians/Format.cmake
	OPTIONS "FORMAT_SKIP_CMAKE NO"
)

if (Format.cmake_ADDED)
	set_target_properties (format check-format fix-format PROPERTIES FOLDER "format_tools")
	set_target_properties (
		clang-format cmake-format check-clang-format check-cmake-format fix-clang-format fix-cmake-format
		PROPERTIES FOLDER "format_tools/helpers"
	)
endif ()

CPMAddPackage (
	NAME sndfile
	GITHUB_REPOSITORY libsndfile/libsndfile
	GIT_TAG 1.0.31
	OPTIONS "BUILD_PROGRAMS OFF" "BUILD_EXAMPLES OFF" "BUILD_SHARED_LIBS OFF" "BUILD_TESTING OFF" "INSTALL_MANPAGES OFF"
			"ENABLE_PACKAGE_CONFIG OFF"
	EXCLUDE_FROM_ALL TRUE
)

if (sndfile_ADDED)
	if(UNIX)
		set_property (TARGET sndfile PROPERTY POSITION_INDEPENDENT_CODE ON)
	endif()
	set_property (TARGET sndfile PROPERTY FOLDER "external_libs")

	set_target_properties (
		sndfile PROPERTIES PUBLIC_HEADER
						   "${sndfile_BINARY_DIR}/include/sndfile.h;${sndfile_SOURCE_DIR}/include/sndfile.hh"
	)

	packageProject (
		NAME sndfile
		VERSION 1.0.31
		BINARY_DIR ${PROJECT_BINARY_DIR}
		INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
		NAMESPACE Sndfile
		DISABLE_VERSION_SUFFIX YES
	)
endif ()

CPMAddPackage (
	NAME samplerate
	GITHUB_REPOSITORY libsndfile/libsamplerate
	GIT_TAG 0.2.1
	OPTIONS "LIBSAMPLERATE_EXAMPLES OFF" "BUILD_TESTING OFF" "LIBSAMPLERATE_INSTALL OFF" "BUILD_SHARED_LIBS ON"
	EXCLUDE_FROM_ALL TRUE
)

if (samplerate_ADDED)
	set_property (TARGET samplerate PROPERTY FOLDER "external_libs")

	packageProject (
		NAME samplerate
		VERSION 0.2.1
		BINARY_DIR ${PROJECT_BINARY_DIR}
		INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
		NAMESPACE SampleRate
		DISABLE_VERSION_SUFFIX YES
	)
endif ()

if (ITA_BASE_WITH_OLD_RAVEN_OPS)
	foreach (spline_file include/spline.h src/spline.c)
		set (spline_path "${CMAKE_CURRENT_BINARY_DIR}/_external/spline/${spline_file}")
		set (spline_size 0)
		if (EXISTS "${spline_path}")
			file (SIZE "${spline_path}" spline_size)
		endif ()
		if (spline_size EQUAL 0)
			get_filename_component (spline_name "${spline_file}" NAME)
			file (DOWNLOAD "https://people.sc.fsu.edu/~jburkardt/c_src/spline/${spline_name}"
				"${spline_path}" STATUS spline_status)
			list (GET spline_status 0 spline_result)
			if (NOT spline_result EQUAL 0)
				message (FATAL_ERROR "Failed to download ${spline_name}: ${spline_status}")
			endif ()
		endif ()
	endforeach ()

	if (EXISTS ${CMAKE_CURRENT_BINARY_DIR}/_external/spline/include/spline.h
		AND EXISTS ${CMAKE_CURRENT_BINARY_DIR}/_external/spline/src/spline.c
	)
		foreach (spline_file include/spline.h src/spline.c)
			set (spline_path "${CMAKE_CURRENT_BINARY_DIR}/_external/spline/${spline_file}")
			include ("${CMAKE_CURRENT_LIST_DIR}/PatchSpline.cmake")
		endforeach ()

		add_library (
			spline STATIC ${CMAKE_CURRENT_BINARY_DIR}/_external/spline/include/spline.h
						  ${CMAKE_CURRENT_BINARY_DIR}/_external/spline/src/spline.c
		)
		add_library (Spline::spline ALIAS spline)
		set_property (TARGET spline PROPERTY POSITION_INDEPENDENT_CODE ON)

		set_source_files_properties (${CMAKE_CURRENT_BINARY_DIR}/_external/spline/src/spline.c PROPERTIES LANGUAGE CXX)

		target_include_directories (
			spline SYSTEM PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/_external/spline/include>
								 $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/spline>
		)

		set_property (TARGET spline PROPERTY FOLDER "external_libs")

		packageProject (
			NAME spline
			VERSION 1.0
			BINARY_DIR ${PROJECT_BINARY_DIR}
			INCLUDE_DIR ${CMAKE_CURRENT_BINARY_DIR}/_external/spline/include
			INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/spline
			NAMESPACE Spline
			DISABLE_VERSION_SUFFIX YES
		)
	endif ()

endif ()

CPMAddPackage (
	NAME nlohmann_json
	GITHUB_REPOSITORY nlohmann/json
	VERSION 3.10.1
	OPTIONS "JSON_BuildTests OFF" "JSON_Install ON"
)

CPMAddPackage (
	NAME eigen
	GIT_REPOSITORY https://gitlab.com/libeigen/eigen
	GIT_TAG 3.4.0
	OPTIONS "EIGEN_BUILD_DOC OFF" "BUILD_TESTING OFF"
)

if (eigen_ADDED)
	set_target_properties (
		blas
		demos
		eigen_blas
		eigen_blas_static
		lapack
		eigen_lapack
		eigen_lapack_static
		uninstall
		PROPERTIES FOLDER external_libs/eigen
	)
endif ()

# External libs for testing
if (NOT TARGET Catch2)
	CPMAddPackage (
		NAME catch2
		GITHUB_REPOSITORY catchorg/Catch2
		VERSION 3.3.0
		OPTIONS "CATCH_INSTALL_DOCS OFF"
	)
endif ()

if (ITA_CORE_LIBS_WITH_TESTS)
	CPMAddPackage (
		NAME FakeIt
		GITHUB_REPOSITORY eranpeer/FakeIt
		GIT_TAG 2.3.0
		DOWNLOAD_ONLY ON
	)
endif ()

if (NOT TARGET IHTAUtilityLibs)
	set (UTILS_LIBS_BRANCH "master")
	find_package (Git)
	if (GIT_FOUND)
		execute_process (
			COMMAND ${GIT_EXECUTABLE} rev-parse --abbrev-ref HEAD
			WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
			OUTPUT_VARIABLE GIT_BRANCH
			OUTPUT_STRIP_TRAILING_WHITESPACE
		)
		if (NOT GIT_BRANCH STREQUAL "master")
			set (UTILS_LIBS_BRANCH "develop")
		endif ()
	endif ()
	CPMAddPackage (
		NAME IHTAUtilityLibs
		GIT_REPOSITORY https://github.com/IHTA-RWTH-Aachen-University/IHTAUtilityLibs
		GIT_TAG ${UTILS_LIBS_BRANCH}
		OPTIONS "WITH_IHTA_3D_MATH ON" "WITH_IHTA_DIRECTIVITY OFF"
		EXCLUDE_FROM_ALL TRUE
	)
endif ()

if (NOT TARGET IHTA::IHTA3DMath)
	message (FATAL_ERROR
		"ITABase requires IHTA3DMath. Use the feature/3D-math branch of IHTAUtilityLibs "
		"and enable WITH_IHTA_3D_MATH. Check CPM_IHTAUtilityLibs_SOURCE if using a local checkout.")
endif ()
