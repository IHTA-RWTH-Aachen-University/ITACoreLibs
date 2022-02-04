set (CPM_DOWNLOAD_VERSION 0.32.2)
set (CPM_DOWNLOAD_LOCATION "${CMAKE_BINARY_DIR}/cmake/CPM_${CPM_DOWNLOAD_VERSION}.cmake")

if (NOT (EXISTS ${CPM_DOWNLOAD_LOCATION}))
	message (STATUS "Downloading CPM.cmake")
	file (DOWNLOAD https://github.com/TheLartians/CPM.cmake/releases/download/v${CPM_DOWNLOAD_VERSION}/CPM.cmake
		  ${CPM_DOWNLOAD_LOCATION}
	)
else (NOT (EXISTS ${CPM_DOWNLOAD_LOCATION}))
	message ("CPM already exists, do not need to download")
endif (NOT (EXISTS ${CPM_DOWNLOAD_LOCATION}))

include (${CPM_DOWNLOAD_LOCATION})

CPMAddPackage (
	NAME DSPFilters
	GITHUB_REPOSITORY vinniefalco/DSPFilters
	GIT_TAG master
	DOWNLOAD_ONLY ON
)

if (DSPFilters_ADDED)
	find_package (Git 2.29 REQUIRED)
	execute_process (
		COMMAND ${GIT_EXECUTABLE} apply --check "${CMAKE_CURRENT_LIST_DIR}/patches/namspace_alias.patch"
		RESULT_VARIABLE patch_ok
		WORKING_DIRECTORY ${DSPFilters_SOURCE_DIR}
		ERROR_QUIET
	)

	if (${patch_ok} STREQUAL "0")
		execute_process (
			COMMAND ${GIT_EXECUTABLE} apply --whitespace=fix
					"${CMAKE_CURRENT_LIST_DIR}/patches/namspace_alias.patch"
			RESULT_VARIABLE patch_ok
			WORKING_DIRECTORY ${DSPFilters_SOURCE_DIR}
		)
	endif ()

	file (GLOB_RECURSE DSPFilters_sources ${DSPFilters_SOURCE_DIR}/shared/DSPFilters/source/**.cpp
		  ${DSPFilters_SOURCE_DIR}/shared/DSPFilters/include/DspFilters/**.h
	)

	add_library (DSPFilters STATIC ${DSPFilters_sources})
	add_library (DSPFilters::DSPFilters ALIAS DSPFilters)

	target_include_directories (
		DSPFilters PUBLIC $<BUILD_INTERFACE:${DSPFilters_SOURCE_DIR}/shared/DSPFilters/include>
						  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/DspFilters>
	)

	set_property (TARGET DSPFilters PROPERTY FOLDER "external_libs")

	packageProject (
		NAME DSPFilters
		VERSION 1.0.0
		BINARY_DIR ${PROJECT_BINARY_DIR}
		INCLUDE_DIR ${DSPFilters_SOURCE_DIR}/shared/DSPFilters/include
		INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/DspFilters
		NAMESPACE DSPFilters
		DISABLE_VERSION_SUFFIX YES
	)
endif ()
