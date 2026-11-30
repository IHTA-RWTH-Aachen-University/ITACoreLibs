CPMAddPackage (
	NAME openDAFF
	GIT_REPOSITORY https://git.code.sf.net/p/opendaff/git
	GIT_TAG master
	# OPTIONS "OPENDAFF_BUILD_DAFFLIBS_SHARED ${BUILD_SHARED_LIBS}" EXCLUDE_FROM_ALL TRUE
	DOWNLOAD_ONLY ON
)

if (openDAFF_ADDED)
	add_library (
		DAFF
		"${openDAFF_SOURCE_DIR}/include/DAFF.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFContent.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFContentDFT.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFContentIR.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFContentMPS.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFContentMS.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFContentPS.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFDefs.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFMetadata.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFProperties.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFReader.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFSCTransform.h"
		"${openDAFF_SOURCE_DIR}/include/DAFFUtils.h"
		"${openDAFF_SOURCE_DIR}/src/DAFFHeader.h"
		"${openDAFF_SOURCE_DIR}/src/DAFFMetadataImpl.h"
		"${openDAFF_SOURCE_DIR}/src/DAFFMetadataImpl.cpp"
		"${openDAFF_SOURCE_DIR}/src/DAFFPropertiesImpl.h"
		"${openDAFF_SOURCE_DIR}/src/DAFFReader.cpp"
		"${openDAFF_SOURCE_DIR}/src/DAFFReaderImpl.h"
		"${openDAFF_SOURCE_DIR}/src/DAFFReaderImpl.cpp"
		"${openDAFF_SOURCE_DIR}/src/DAFFSCTransform.cpp"
		"${openDAFF_SOURCE_DIR}/src/DAFFUtils.cpp"
		"${openDAFF_SOURCE_DIR}/src/Utils.h"
		"${openDAFF_SOURCE_DIR}/src/Utils.cpp"
	)

	target_include_directories (
		DAFF PUBLIC $<BUILD_INTERFACE:${openDAFF_SOURCE_DIR}/include>
					$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/openDAFF>
	)

	target_compile_definitions (DAFF PUBLIC $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,DAFF_DLL,> $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,DAFF_DLL_EXPORTS,>)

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
