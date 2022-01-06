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
	NAME openDAFF
	GIT_REPOSITORY https://git.code.sf.net/p/opendaff/git
	GIT_TAG master
	OPTIONS "OPENDAFF_BUILD_DAFFLIBS_SHARED ${BUILD_SHARED_LIBS}"
	EXCLUDE_FROM_ALL TRUE
)

if (openDAFF_ADDED)
	target_include_directories (
		DAFF PUBLIC $<BUILD_INTERFACE:${openDAFF_SOURCE_DIR}/include> $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/openDAFF>
	)

	set_target_properties (DAFF PROPERTIES FOLDER "external_libs")

	packageProject (
		NAME DAFF
		VERSION 17.0.0
		BINARY_DIR ${PROJECT_BINARY_DIR}
		INCLUDE_DIR ${openDAFF_SOURCE_DIR}/include
		INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/openDAFF
		COMPATIBILITY ExactVersion
		NAMESPACE DAFF
		DEPENDENCIES ""
		DISABLE_VERSION_SUFFIX YES
	)
endif ()
