cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

project(ITABase 
    VERSION 2020.0
    LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakeDependentOption)
include(CMakePackageConfigHelpers)

option( ITA_BASE_WITH_FASTMATH_IPP "Build with IPP implementation of fast math ops (requires license for redistribution)" OFF )
option( ITA_BASE_WITH_FASTMATH_ASSEMBLER "Build with assembler implementation of fast math ops" OFF )
option( ITA_BASE_WITH_SNDFILE "Build with libsndfile to read/write audio samples for ITASampleFrame" ON )
option( ITA_BASE_WITH_SAMPLERATE "Build with libsamplerate to auto-convert between samplerates" ON )
option( ITA_BASE_WITH_OLD_ATOMICS "Build with old atomic code for non-C++11 compatible compilers" OFF )
option( ITA_BASE_WITH_REGULAR_EXPRESSIONS "Build with old regular expressions code for string manipulation" OFF )
option( ITA_BASE_WITH_CONFIG_OLD_IMPL "Build with old INI file configuration implementation (uses legacy regular expressions)" OFF )
option( ITA_BASE_WITH_OLD_RAVEN_OPS "Build with old ITAOps helper functions implementation (legacy code for RAVEN compatibility, adds GPL-licensed libs!)" OFF )

add_subdirectory(external_libs)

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

option( ITA_BASE_WITH_JSON_SUPPORT OFF "Build ITA Base with JSON support")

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

target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_11)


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
