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

if (NOT CPM_openDAFF_SOURCE)
	message (
		WARNING
			"The download of the openDAFF source can fail. To be safe, download it manually and set the variable 'CPM_openDAFF_SOURCE' to the source folder."
	)
endif ()

CPMAddPackage (
	NAME openDAFF
	URL https://sourceforge.net/code-snapshots/git/o/op/opendaff/git.git/opendaff-git-cda7126ccdc55a544701b3daa06ee70b15975ce9.zip
	OPTIONS "OPENDAFF_BUILD_DAFFLIBS_SHARED ${BUILD_SHARED_LIBS}"
	EXCLUDE_FROM_ALL TRUE
)

if (openDAFF_ADDED)
	target_include_directories (
		DAFF PUBLIC $<BUILD_INTERFACE:${openDAFF_SOURCE_DIR}/include> $<INSTALL_INTERFACE:INCLUDE_PATH>
	)

	set_target_properties (DAFF PROPERTIES FOLDER "external_libs")

	packageProject (
		NAME DAFF
		VERSION 17.0.0
		BINARY_DIR ${PROJECT_BINARY_DIR}
		INCLUDE_DIR ${openDAFF_SOURCE_DIR}/include
		INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
		COMPATIBILITY ExactVersion
		NAMESPACE DAFF
		DEPENDENCIES ""
		DISABLE_VERSION_SUFFIX YES
	)
endif ()
