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


if (ITA_BASE_WITH_REGULAR_EXPRESSIONS)
	set (AVAILABLE_SUB_PROJECTS zlib)

	CPMAddPackage (
		NAME pcre
		URL https://sourceforge.net/projects/pcre/files/pcre/8.45/pcre-8.45.tar.bz2
		OPTIONS "PCRE_BUILD_PCREGREP OFF" "PCRE_BUILD_TESTS OFF" "PCRE_SHOW_REPORT OFF" "BUILD_SHARED_LIBS OFF"
				"CMAKE_SKIP_INSTALL_RULES TRUE" "PCRE_SUPPORT_LIBZ OFF"
		EXCLUDE_FROM_ALL TRUE
	)

	if (pcre_ADDED)
		# Static PCRE libraries are linked into the shared ITABase library.
		set_target_properties (pcre pcrecpp pcreposix PROPERTIES POSITION_INDEPENDENT_CODE ON)
		set_property (TARGET pcre PROPERTY FOLDER "external_libs")
		set_property (TARGET pcrecpp PROPERTY FOLDER "external_libs")
		set_property (TARGET pcreposix PROPERTY FOLDER "external_libs")
		target_include_directories (
			pcre PUBLIC $<BUILD_INTERFACE:${pcre_SOURCE_DIR}> $<BUILD_INTERFACE:${pcre_BINARY_DIR}>
		)
		target_include_directories (
			pcrecpp PUBLIC $<BUILD_INTERFACE:${pcre_SOURCE_DIR}> $<BUILD_INTERFACE:${pcre_BINARY_DIR}>
		)
		# target_link_libraries(pcrecpp PRIVATE pcre) target_include_directories(pcrecpp PUBLIC ${pcre_SOURCE_DIR})
	endif ()

	set_target_properties (pcre PROPERTIES PUBLIC_HEADER ${pcre_BINARY_DIR}/pcre.h)

	set_target_properties (
		pcrecpp
		PROPERTIES
			PUBLIC_HEADER
			"${pcre_SOURCE_DIR}/pcrecpp.h;${pcre_SOURCE_DIR}/pcre_scanner.h;${pcre_BINARY_DIR}/pcrecpparg.h;${pcre_BINARY_DIR}/pcre_stringpiece.h;${pcre_BINARY_DIR}/pcre.h"
	)

	packageProject (
		NAME pcre
		VERSION 8.45
		BINARY_DIR ${PROJECT_BINARY_DIR}
		INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
		NAMESPACE pcre
		DISABLE_VERSION_SUFFIX YES
	)

	packageProject (
		NAME pcrecpp
		VERSION 8.45
		BINARY_DIR ${PROJECT_BINARY_DIR}
		INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
		NAMESPACE pcre
		DISABLE_VERSION_SUFFIX YES
	)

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
	CPMAddPackage (
		NAME IHTAUtilityLibs
		GIT_REPOSITORY https://git.rwth-aachen.de/ita/ihtautilitylibs
		GIT_TAG feature/3D-math
		# ITACoreLibs does not use directivity. Configuring it also pulls in
		# HDF5/NetCDF and their patch steps, even with EXCLUDE_FROM_ALL.
		OPTIONS "WITH_IHTA_3D_MATH ON" "WITH_IHTA_DIRECTIVITY OFF"
		# Build required utility libraries through their consumers; keep unrelated
		# dependency tests and applications out of the default ITACoreLibs build.
		EXCLUDE_FROM_ALL TRUE
	)
endif ()
#TODO: remove this check when 3D_MATH stuff gets merged into main branch of IHTAUtilityLibs
if (NOT TARGET IHTA::IHTA3DMath)
	message (FATAL_ERROR
		"ITABase requires IHTA3DMath. Use the feature/3D-math branch of IHTAUtilityLibs "
		"and enable WITH_IHTA_3D_MATH. Check CPM_IHTAUtilityLibs_SOURCE if using a local checkout.")
endif ()
