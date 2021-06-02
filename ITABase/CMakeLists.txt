cmake_minimum_required( VERSION 2.8 )

project( ITABase )

list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )

# dependencies
vista_use_package( VistaCoreLibs REQUIRED COMPONENTS VistaBase VistaInterProcComm VistaTools FIND_DEPENDENCIES )
vista_use_package( sndfile )
vista_use_package( samplerate )
vista_use_package( IPP QUIET )
vista_use_package( SimpleIni QUIET )
vista_use_package( SPLINE REQUIRED )
vista_find_package( libjson OPTIONAL QUIET )
vista_use_package( Eigen REQUIRED )

if ( NOT WIN32 )
	vista_use_package ( Threads REQUIRED )
	list ( APPEND VISTA_USE_PACKAGE_LIBRARIES pthread )
endif ()


if( NOT DEFINED ITA_BASE_WITH_FASTMATH_IPP )
	set( ITA_BASE_WITH_FASTMATH_IPP OFF CACHE BOOL "Build with IPP implementation of fast math ops (requires license for redistribution)" )
endif( )

if( NOT DEFINED ITA_BASE_WITH_FASTMATH_ASSEMBLER )
	set( ITA_BASE_WITH_FASTMATH_ASSEMBLER OFF CACHE BOOL "Build with assembler implementation of fast math ops" )
endif( )

if( NOT DEFINED ITA_BASE_WITH_SNDFILE )
	set( ITA_BASE_WITH_SNDFILE ON CACHE BOOL "Build with libsndfile to read/write audio samples for ITASampleFrame" )
endif( )

if( NOT DEFINED ITA_BASE_WITH_SAMPLERATE )
	set( ITA_BASE_WITH_SAMPLERATE ON CACHE BOOL "Build with libsamplerate to auto-convert between samplerates" )
endif( )

if( NOT DEFINED ITA_BASE_WITH_OLD_ATOMICS )
	set( ITA_BASE_WITH_OLD_ATOMICS OFF CACHE BOOL "Build with old atomic code for non-C++11 compatible compilers" )
endif( )

if( NOT DEFINED ITA_BASE_WITH_REGULAR_EXPRESSIONS )
	set( ITA_BASE_WITH_REGULAR_EXPRESSIONS OFF CACHE BOOL "Build with old regular expressions code for string manipulation" )
endif( )

if( NOT DEFINED ITA_BASE_WITH_CONFIG_OLD_IMPL )
	set( ITA_BASE_WITH_CONFIG_OLD_IMPL OFF CACHE BOOL "Build with old INI file configuration implementation (uses legacy regular expressions)" )
endif( )

if( NOT DEFINED ITA_BASE_WITH_OLD_RAVEN_OPS )
	set( ITA_BASE_WITH_OLD_RAVEN_OPS OFF CACHE BOOL "Build with old ITAOps helper functions implementation (legacy code for RAVEN compatibility, adds GPL-licensed libs!)" )
endif( )

if( ITA_BASE_WITH_REGULAR_EXPRESSIONS )
	vista_use_package( PCRE QUIET )
endif( )

if( NOT DEFINED ITA_BASE_WITH_JSON_SUPPORT )
	set( ITA_BASE_WITH_JSON_SUPPORT ${LIBJSON_FOUND} CACHE BOOL "Build ITA Base with JSON support" )
endif( )



# includes
include_directories( "include" )

# sources
include( "include/_SourceFiles.cmake" )
include( "src/_SourceFiles.cmake" )


if( ITA_BASE_WITH_JSON_SUPPORT )
	vista_use_package( libjson REQUIRED )
	add_definitions( -DWITH_JSON_SUPPORT )
endif( )


# Win32 implementations
if( WIN32 ) # see _SourceFiles.cmake in subfolders
else( )
	add_definitions( -DUSE_SIMPLEINI )
endif( )

if( VSNDFILE_FOUND AND ITA_BASE_WITH_SNDFILE  ) #see _SourceFiles.cmake in subfolders
	add_definitions( -DITABASE_WITH_SNDFILE )
endif( )

if( VSAMPLERATE_FOUND AND ITA_BASE_WITH_SAMPLERATE )
	# see _SourceFiles.cmake in subfolders
endif( )

if( VIPP_FOUND AND ITA_BASE_WITH_FASTMATH_IPP )
	# see _SourceFiles.cmake in subfolders
elseif( ITA_BASE_WITH_FASTMATH_ASSEMBLER )
	# not recommended; see _SourceFiles.cmake in subfolders
endif( )

if( ITA_BASE_WITH_OLD_ATOMICS ) # see _SourceFiles.cmake in subfolders
endif( )

if( ITA_BASE_WITH_OLD_RAVEN_OPS )
	if( NOT ITA_BASE_WITH_CONFIG_OLD_IMPL )
		message( FATAL_ERROR "ITABase old RAVEN ops requires regular expressions and old config implementation. Please activate." )
	endif( )
	if( NOT VSPLINE_FOUND )
		message( FATAL_ERROR "ITABase old RAVEN ops requires SPLINE, which was not found. Please provide." )
	endif( )
	# see _SourceFiles.cmake in subfolders
endif( )

if( VPCRE_FOUND AND ITA_BASE_WITH_REGULAR_EXPRESSIONS ) # see _SourceFiles.cmake in subfolders
	add_definitions( -DPCRE_STATIC )
endif( )

if( ITA_BASE_WITH_CONFIG_OLD_IMPL AND NOT ITA_BASE_WITH_CONFIG_SIMPLE_INI )
	if( NOT ITA_BASE_WITH_REGULAR_EXPRESSIONS )
		message( FATAL_ERROR "ITABase old config implementation requires regular expressions. Please activate." )
	endif( )
	# see _SourceFiles.cmake in subfolders
endif( )


# preprocessor
if( BUILD_SHARED_LIBS )
	add_definitions( -DITA_BASE_EXPORT )
else( )
	add_definitions( -DITA_BASE_STATIC )
endif( )

if( ITA_VISTA_BUILD_STATIC )
	add_definitions( -DVISTABASE_STATIC -DVISTAMATH_STATIC -DVISTAASPECTS_STATIC -DVISTATOOLS_STATIC -DVISTAINTERPROCCOMM_STATIC )
	if( WIN32 )
		list( APPEND VISTA_USE_PACKAGE_LIBRARIES Ws2_32 )
	endif( )
endif( )

if( NOT WIN32 )
	add_definitions( -std=gnu++11 )
endif( )


# linker
add_library( ITABase ${ProjectSources} )
target_link_libraries( ITABase ${VISTA_USE_PACKAGE_LIBRARIES} )


# configure
vista_configure_lib( ITABase )
vista_install( ITABase )
set( ITABASE_INCLUDE_OUTDIR "${CMAKE_CURRENT_SOURCE_DIR}/include" )
vista_create_cmake_configs( ITABase )
vista_create_default_info_file( ITABase )

set_property( TARGET ITABase PROPERTY FOLDER "ITACoreLibs" )


# tests
if( ITA_CORE_LIBS_WITH_TESTS )
	set( ITABASE_COMMON_BUILD TRUE )
	add_subdirectory( "${CMAKE_CURRENT_SOURCE_DIR}/tests" )
endif( )
