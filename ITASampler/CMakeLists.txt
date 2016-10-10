cmake_minimum_required( VERSION 2.8 )

project( ITASampler )

list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )

# dependencies
vista_use_package( ITABase REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITADataSources REQUIRED FIND_DEPENDENCIES )


if( NOT DEFINED ITA_CORE_LIBS_BUILD_STATIC )
	set( ITA_CORE_LIBS_BUILD_STATIC OFF CACHE BOOL "Build all ITA core libs in static mode" )
endif( NOT DEFINED ITA_CORE_LIBS_BUILD_STATIC )

if( NOT DEFINED ITA_VISTA_BUILD_STATIC )
	set( ITA_VISTA_BUILD_STATIC OFF CACHE BOOL "Build against static ViSTA libraries" )
endif( NOT DEFINED ITA_VISTA_BUILD_STATIC )

# includes
include_directories( "include" )


# sources
set( ITASamplerHeader
	"include/ITASampleClock.h"
	"include/ITASamplerDefinition.h"
	"include/ITASoundSample.h"
	"include/ITASoundSamplePool.h"
	"include/ITASoundSampler.h"
	)
set( ITASamplerSources
	"src/ITASoundSampler.cpp"
	"src/ITASoundSampleImpl.cpp"
	"src/ITASoundSampleImpl.h"
	"src/ITASoundSamplePool.cpp"
	"src/ITASoundSamplePoolImpl.cpp"
	"src/ITASoundSamplePoolImpl.h"
	"src/ITASoundSamplerImpl.h"
	"src/ITASoundSamplerImpl.cpp"
	"src/ITASoundSamplerImpl.h"
	"src/ITASoundSamplerImpl.cpp"
	"src/ITASoundSamplerPlayback.h"
	"src/ITASoundSamplerSlot.h"
	"src/ITASoundSamplerSlotbuffer.h"
	"src/ITASoundSamplerSlotbuffer.cpp"
	"src/PlaybackIDGenerator.cpp"
	"src/PlaybackIDGenerator.h"
	)


# compiler settings
if( NOT ITA_CORE_LIBS_BUILD_STATIC )
	add_definitions( -DITA_SAMPLER_EXPORT )
else( NOT ITA_CORE_LIBS_BUILD_STATIC )
	add_definitions( -DITA_BASE_STATIC -ITA_DATA_SOURCES_STATIC -DITA_SAMPLER_STATIC )
	set( BUILD_SHARED_LIBS_TEMP ${BUILD_SHARED_LIBS} )
	if( BUILD_SHARED_LIBS )
		set( BUILD_SHARED_LIBS OFF )
		message( "Ignoring activated BUILD_SHARED_LIBS temporary because static ITA core libs requested" )
	endif( BUILD_SHARED_LIBS )
endif( NOT ITA_CORE_LIBS_BUILD_STATIC )
if( ITA_VISTA_BUILD_STATIC )
	add_definitions( -DVISTABASE_STATIC -DVISTAMATH_STATIC -DVISTAASPECTS_STATIC -DVISTATOOLS_STATIC -DVISTAINTERPROCCOMM_STATIC )
endif( ITA_VISTA_BUILD_STATIC )


# linker
add_library( ITASampler ${ITASamplerHeader} ${ITASamplerSources} )
target_link_libraries( ITASampler ${VISTA_USE_PACKAGE_LIBRARIES} )

set( BUILD_SHARED_LIBS ${BUILD_SHARED_LIBS_TEMP} )


# config
vista_configure_lib( ITASampler )
vista_install( ITASampler )
set( ITASAMPLER_INCLUDE_OUTDIR "${CMAKE_CURRENT_SOURCE_DIR}/include" )
vista_create_cmake_configs( ITASampler )
vista_create_default_info_file( ITASampler )

set_property( TARGET ITASampler PROPERTY FOLDER "ITACoreLibs" )

	
# tests
set( ITASAMPLER_COMMON_BUILD TRUE )
add_subdirectory( "${CMAKE_CURRENT_SOURCE_DIR}/tests" )
