cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

project(ITABase 
    VERSION 2020.0
    LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakeDependentOption)
include(CMakePackageConfigHelpers)

set(CPM_DOWNLOAD_VERSION 0.32.2)
set(CPM_DOWNLOAD_LOCATION
    "${CMAKE_BINARY_DIR}/cmake/CPM_${CPM_DOWNLOAD_VERSION}.cmake")

if(NOT (EXISTS ${CPM_DOWNLOAD_LOCATION}))
  message(STATUS "Downloading CPM.cmake")
  file(
    DOWNLOAD
    https://github.com/TheLartians/CPM.cmake/releases/download/v${CPM_DOWNLOAD_VERSION}/CPM.cmake
    ${CPM_DOWNLOAD_LOCATION})
else(NOT (EXISTS ${CPM_DOWNLOAD_LOCATION}))
  message("CPM already exists, do not need to download")
endif(NOT (EXISTS ${CPM_DOWNLOAD_LOCATION}))

include(${CPM_DOWNLOAD_LOCATION})

CPMAddPackage( 
    NAME sndfile
    GITHUB_REPOSITORY libsndfile/libsndfile
    GIT_TAG 1.0.31
    OPTIONS "BUILD_PROGRAMS OFF" "BUILD_EXAMPLES OFF" "BUILD_SHARED_LIBS ON" "BUILD_TESTING OFF"
)

if( sndfile_ADDED )
    set_property( TARGET sndfile PROPERTY FOLDER "external_libs" )
    set_property( TARGET GENFILES PROPERTY FOLDER "external_libs" )
    export( EXPORT SndFileTargets 
        FILE "${sndfile_BINARY_DIR}/cmake/SndFileTargets.cmake"
        NAMESPACE SndFile::)
endif()

CPMAddPackage( 
    NAME samplerate
    GITHUB_REPOSITORY libsndfile/libsamplerate
    GIT_TAG 0.2.1
    OPTIONS "LIBSAMPLERATE_EXAMPLES OFF" "BUILD_TESTING OFF" "LIBSAMPLERATE_INSTALL ON" "BUILD_SHARED_LIBS ON"
)

if ( samplerate_ADDED )
    set_property( TARGET samplerate PROPERTY FOLDER "external_libs" )
    export( EXPORT SampleRateTargets 
        FILE "${samplerate_BINARY_DIR}/cmake/SampleRateTargets.cmake"
        NAMESPACE SampleRate::)
endif()

file(DOWNLOAD https://people.sc.fsu.edu/~jburkardt/c_src/spline/spline.h ${CMAKE_CURRENT_BINARY_DIR}/_external/spline/include/spline.h)
file(DOWNLOAD https://people.sc.fsu.edu/~jburkardt/c_src/spline/spline.c ${CMAKE_CURRENT_BINARY_DIR}/_external/spline/src/spline.c)

if (EXISTS ${CMAKE_CURRENT_BINARY_DIR}/_external/spline/include/spline.h AND EXISTS ${CMAKE_CURRENT_BINARY_DIR}/_external/spline/src/spline.c)
    add_library(spline STATIC ${CMAKE_CURRENT_BINARY_DIR}/_external/spline/include/spline.h ${CMAKE_CURRENT_BINARY_DIR}/_external/spline/src/spline.c )
    add_library(Spline::spline ALIAS spline)

    set_source_files_properties(${CMAKE_CURRENT_BINARY_DIR}/_external/spline/src/spline.c PROPERTIES LANGUAGE CXX)

    target_include_directories( spline 
        SYSTEM PUBLIC 
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/_external/spline/include>
        $<INSTALL_INTERFACE:INCLUDE_PATH>)

    set_property( TARGET spline PROPERTY FOLDER "external_libs" )
endif()

CPMAddPackage( 
    NAME vista
    URL "https://sourceforge.net/projects/vistavrtoolkit/files/ViSTA-1.16/Vista-1.16.0-src.zip"
    DOWNLOAD_ONLY YES
)

if( vista_ADDED )

    #############################################################################################################################
    ### vista_base
    #############################################################################################################################

    file(GLOB_RECURSE vista_base_sources ${vista_SOURCE_DIR}/VistaCoreLibs/VistaBase/**.cpp ${vista_SOURCE_DIR}/VistaCoreLibs/VistaBase/**.h)
    
    add_library(vista_base ${vista_base_sources} )
    add_library(vista::vista_base ALIAS vista_base)

    target_include_directories( vista_base 
        PUBLIC 
        $<BUILD_INTERFACE:${vista_SOURCE_DIR}/VistaCoreLibs>
        $<INSTALL_INTERFACE:INCLUDE_PATH>)
        
    set_property( TARGET vista_base PROPERTY FOLDER "vista_libs" )

    if( BUILD_SHARED_LIBS AND NOT ITA_VISTA_BUILD_STATIC )
        target_compile_definitions( vista_base 
            PUBLIC 
            VISTABASE_EXPORTS
        )
    else( )
        target_compile_definitions( vista_base 
            PRIVATE
            VISTABASE_STATIC
        )
    endif( )

    #############################################################################################################################
    ### vista_aspects
    #############################################################################################################################

    file(GLOB_RECURSE vista_aspects_sources ${vista_SOURCE_DIR}/VistaCoreLibs/VistaAspects/**.cpp ${vista_SOURCE_DIR}/VistaCoreLibs/VistaAspects/**.h)
    
    add_library(vista_aspects ${vista_aspects_sources} )
    add_library(vista::vista_aspects ALIAS vista_aspects)

    target_include_directories( vista_aspects 
        PUBLIC 
        $<BUILD_INTERFACE:${vista_SOURCE_DIR}/VistaCoreLibs>
        $<INSTALL_INTERFACE:INCLUDE_PATH>)

    target_link_libraries( vista_aspects 
        PUBLIC
        vista::vista_base
    )

    if( UNIX AND NOT APPLE )
        target_link_libraries( vista_aspects 
            PUBLIC
            rt
        )
    endif()
        
    set_property( TARGET vista_aspects PROPERTY FOLDER "vista_libs" )

    if( BUILD_SHARED_LIBS AND NOT ITA_VISTA_BUILD_STATIC )
        target_compile_definitions( vista_aspects 
            PUBLIC 
            VISTAASPECTS_EXPORTS
        )
    else( )
        target_compile_definitions( vista_aspects 
            PRIVATE
            VISTAASPECTS_STATIC
        )
    endif( )

    #############################################################################################################################
    ### vista_inter_proc_comm
    #############################################################################################################################

    file(GLOB_RECURSE vista_inter_proc_comm_sources ${vista_SOURCE_DIR}/VistaCoreLibs/VistaInterProcComm/**.cpp ${vista_SOURCE_DIR}/VistaCoreLibs/VistaInterProcComm/**.h)
    
    add_library(vista_inter_proc_comm ${vista_inter_proc_comm_sources} )
    add_library(vista::vista_inter_proc_comm ALIAS vista_inter_proc_comm)

    target_include_directories( vista_inter_proc_comm 
        PUBLIC 
        $<BUILD_INTERFACE:${vista_SOURCE_DIR}/VistaCoreLibs>
        $<INSTALL_INTERFACE:INCLUDE_PATH>)

    target_link_libraries( vista_inter_proc_comm 
        PUBLIC
        vista::vista_base
        vista::vista_aspects
    )

    if( WIN32 )
        target_compile_definitions( vista_inter_proc_comm 
            PUBLIC 
            _USE_WIN32_MUTEX
        )
        target_link_libraries( vista_inter_proc_comm 
            PUBLIC
            winmm
            ws2_32
        )
    elseif( UNIX )
        target_link_libraries( vista_inter_proc_comm 
            PUBLIC
            pthread
        )
    endif()

    option( VISTACORELIBS_IPC_USE_EXCEPTIONS "Specifies wether or nor the IPC throws exceptions when errors occur" ON )

    if( VISTACORELIBS_IPC_USE_EXCEPTIONS )
	    target_compile_definitions( vista_inter_proc_comm 
            PUBLIC 
            VISTA_IPC_USE_EXCEPTIONS
        )
    endif( VISTACORELIBS_IPC_USE_EXCEPTIONS )

    set_property( TARGET vista_inter_proc_comm PROPERTY FOLDER "vista_libs" )

    if( BUILD_SHARED_LIBS AND NOT ITA_VISTA_BUILD_STATIC )
        target_compile_definitions( vista_inter_proc_comm 
            PUBLIC 
            VISTAINTERPROCCOMM_EXPORTS
        )
    else( )
        target_compile_definitions( vista_inter_proc_comm 
            PRIVATE
            VISTAINTERPROCCOMM_STATIC
        )
    endif( )
    
    #############################################################################################################################
    ### vista_math
    #############################################################################################################################

    file(GLOB_RECURSE vista_math_sources ${vista_SOURCE_DIR}/VistaCoreLibs/VistaMath/**.cpp ${vista_SOURCE_DIR}/VistaCoreLibs/VistaMath/**.h)
    
    add_library(vista_math ${vista_math_sources} )
    add_library(vista::vista_math ALIAS vista_math)

    target_include_directories( vista_math 
        PUBLIC 
        $<BUILD_INTERFACE:${vista_SOURCE_DIR}/VistaCoreLibs>
        $<INSTALL_INTERFACE:INCLUDE_PATH>)

    target_link_libraries( vista_math 
        PUBLIC
        vista::vista_base
    )
        
    set_property( TARGET vista_math PROPERTY FOLDER "vista_libs" )

    if( BUILD_SHARED_LIBS AND NOT ITA_VISTA_BUILD_STATIC )
        target_compile_definitions( vista_math 
            PUBLIC 
            VISTAMATH_EXPORTS
        )
    else( )
        target_compile_definitions( vista_math 
            PRIVATE
            VISTAMATH_STATIC
        )
    endif( )

    #############################################################################################################################
    ### vista_tools
    #############################################################################################################################

    file(GLOB vista_tools_sources ${vista_SOURCE_DIR}/VistaCoreLibs/VistaTools/**.cpp ${vista_SOURCE_DIR}/VistaCoreLibs/VistaTools/**.h)
    
    add_library(vista_tools ${vista_tools_sources} )
    add_library(vista::vista_tools ALIAS vista_tools)

    target_include_directories( vista_tools 
        PUBLIC 
        $<BUILD_INTERFACE:${vista_SOURCE_DIR}/VistaCoreLibs>
        $<INSTALL_INTERFACE:INCLUDE_PATH>)
        
    target_link_libraries( vista_tools 
        PUBLIC
        vista::vista_base
        vista::vista_aspects
        vista::vista_inter_proc_comm
        vista::vista_math
    )

    if( WIN32 )
        target_link_libraries( vista_tools 
            PUBLIC
            PowrProf
            dbghelp
            Psapi
        )
    else()
        target_link_libraries( vista_tools 
            PUBLIC
            dl
        )
    endif()

    set_property( TARGET vista_tools PROPERTY FOLDER "vista_libs" )

    if( BUILD_SHARED_LIBS AND NOT ITA_VISTA_BUILD_STATIC )
        target_compile_definitions( vista_tools 
            PUBLIC 
            VISTATOOLS_EXPORTS
        )
    else( )
        target_compile_definitions( vista_tools 
            PRIVATE
            VISTATOOLS_STATIC
        )
    endif( )

endif()

option( ITA_BASE_WITH_FASTMATH_IPP "Build with IPP implementation of fast math ops (requires license for redistribution)" OFF )
option( ITA_BASE_WITH_FASTMATH_ASSEMBLER "Build with assembler implementation of fast math ops" OFF )
option( ITA_BASE_WITH_SNDFILE "Build with libsndfile to read/write audio samples for ITASampleFrame" ON )
option( ITA_BASE_WITH_SAMPLERATE "Build with libsamplerate to auto-convert between samplerates" ON )
option( ITA_BASE_WITH_OLD_ATOMICS "Build with old atomic code for non-C++11 compatible compilers" OFF )
option( ITA_BASE_WITH_REGULAR_EXPRESSIONS "Build with old regular expressions code for string manipulation" OFF )
option( ITA_BASE_WITH_CONFIG_OLD_IMPL "Build with old INI file configuration implementation (uses legacy regular expressions)" OFF )
option( ITA_BASE_WITH_OLD_RAVEN_OPS "Build with old ITAOps helper functions implementation (legacy code for RAVEN compatibility, adds GPL-licensed libs!)" OFF )

# Use source file handling as described in:
# https://crascit.com/2016/01/31/enhanced-source-file-handling-with-target_sources/

add_library( ${PROJECT_NAME} "" )
add_library( ${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME} )

add_subdirectory( "include" )
add_subdirectory( "src" )

target_link_libraries( ${PROJECT_NAME}
    PRIVATE
    SndFile::sndfile
    SampleRate::samplerate
    Spline::spline
    vista::vista_base
    vista::vista_tools
)

# ##############################################################################

if( ITA_BASE_WITH_REGULAR_EXPRESSIONS )
    CPMAddPackage(
        NAME pcre
        URL https://sourceforge.net/projects/pcre/files/pcre/8.45/pcre-8.45.tar.bz2
        OPTIONS "PCRE_BUILD_PCREGREP OFF" "PCRE_BUILD_TESTS OFF" "PCRE_SHOW_REPORT OFF"
    )

    if( pcre_ADDED )
        set_property( TARGET pcre PROPERTY FOLDER "external_libs" )
        set_property( TARGET pcrecpp PROPERTY FOLDER "external_libs" )
        set_property( TARGET pcreposix PROPERTY FOLDER "external_libs" )
    endif()

    target_link_libraries( ${PROJECT_NAME}
        PRIVATE
        pcrecpp
    )

endif( )

option( ITA_BASE_WITH_JSON_SUPPORT ${LIBJSON_FOUND} "Build ITA Base with JSON support")

if( ITA_BASE_WITH_JSON_SUPPORT )
	add_definitions( -DWITH_JSON_SUPPORT )
endif( )

if( ITA_BASE_WITH_OLD_RAVEN_OPS )
	if( NOT ITA_BASE_WITH_CONFIG_OLD_IMPL )
		message( FATAL_ERROR "ITABase old RAVEN ops requires regular expressions and old config implementation. Please activate." )
	endif( )
	if( NOT VSPLINE_FOUND )
		message( FATAL_ERROR "ITABase old RAVEN ops requires SPLINE, which was not found. Please provide." )
	endif( )
endif( )

if( ITA_BASE_WITH_CONFIG_OLD_IMPL AND NOT ITA_BASE_WITH_CONFIG_SIMPLE_INI )
	if( NOT ITA_BASE_WITH_REGULAR_EXPRESSIONS )
		message( FATAL_ERROR "ITABase old config implementation requires regular expressions. Please activate." )
	endif( )
endif( )

# preprocessor
if( BUILD_SHARED_LIBS )
    target_compile_definitions( ${PROJECT_NAME} 
        PRIVATE 
        ITA_BASE_EXPORT
    )
else( )
    target_compile_definitions( ${PROJECT_NAME} 
        PRIVATE
        ITA_BASE_STATIC
    )
endif( )

set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 11)
set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD_REQUIRED ON)


# install & export
cmake_dependent_option(ITABASE_INSTALL
    "Enable generation of ITABase install targets" ON
    "CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR" OFF
)

write_basic_package_version_file(
    "${PROJECT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
    COMPATIBILITY AnyNewerVersion)

configure_package_config_file(
    "${PROJECT_SOURCE_DIR}/${PROJECT_NAME}Config.cmake.in"
    "${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
    INSTALL_DESTINATION "${CMAKE_INSTALL_DATADIR}/cmake/${PROJECT_NAME}"
)

if( ITABASE_INSTALL )
    install(TARGETS ${PROJECT_NAME} spline vista_base vista_aspects vista_inter_proc_comm vista_math vista_tools
        EXPORT ${PROJECT_NAME}Targets
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    )

    if( ITA_BASE_WITH_REGULAR_EXPRESSIONS )
        install(TARGETS pcre pcrecpp
            EXPORT ${PROJECT_NAME}Targets
            RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
            LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
            ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
            INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        )
    endif()

    install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/
        DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
        FILES_MATCHING PATTERN "*.h")

    install(EXPORT ${PROJECT_NAME}Targets
        FILE ${PROJECT_NAME}Targets.cmake
        NAMESPACE ${PROJECT_NAME}::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
    )

    install(FILES
          "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
          "${PROJECT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
    )

    export(EXPORT ${PROJECT_NAME}Targets
       FILE "${CMAKE_CURRENT_BINARY_DIR}/cmake/${PROJECT_NAME}Targets.cmake"
       NAMESPACE ${PROJECT_NAME}::
    )
endif()

# tests
if( ITA_CORE_LIBS_WITH_TESTS )
	set( ITABASE_COMMON_BUILD TRUE )
	add_subdirectory( "${CMAKE_CURRENT_SOURCE_DIR}/tests" )
endif( )
