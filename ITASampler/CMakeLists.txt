cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (
	ITASampler
	VERSION 2021.0
	LANGUAGES CXX C
)

set (CMAKE_DEBUG_POSTFIX "-d")

if (NOT DEFINED CMAKE_RUNTIME_OUTPUT_DIRECTORY AND WIN32)
	set (CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/bin)
	set (CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/lib)
	set (CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>/lib)
endif ()

# Organize targets in folders in Visual Studio
if (CMAKE_GENERATOR MATCHES "Visual Studio")
	set_property (GLOBAL PROPERTY USE_FOLDERS ON)
endif ()

# Options
option (ITA_SAMPLER_WITH_TESTS "Build the tests for the library" OFF)

# Library
add_library (
	${PROJECT_NAME}
	include/ITASampleClock.h
	include/ITASamplerDefinition.h
	include/ITASoundSample.h
	include/ITASoundSamplePool.h
	include/ITASoundSampler.h
	src/ITASoundSampler.cpp
	src/ITASoundSampleImpl.cpp
	src/ITASoundSampleImpl.h
	src/ITASoundSamplePool.cpp
	src/ITASoundSamplePoolImpl.cpp
	src/ITASoundSamplePoolImpl.h
	src/ITASoundSamplerImpl.h
	src/ITASoundSamplerImpl.cpp
	src/ITASoundSamplerImpl.h
	src/ITASoundSamplerImpl.cpp
	src/ITASoundSamplerPlayback.h
	src/ITASoundSamplerSlot.h
	src/ITASoundSamplerSlotbuffer.h
	src/ITASoundSamplerSlotbuffer.cpp
	src/PlaybackIDGenerator.cpp
	src/PlaybackIDGenerator.h
)
add_library (${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

# Set include directory for library
target_include_directories (
	${PROJECT_NAME} PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
						   $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/ITASampler>
)

# Linking
target_link_libraries (${PROJECT_NAME} PRIVATE ITABase::ITABase ITADataSources::ITADataSources)

# Definitions for Shared/Static
target_compile_definitions (
	${PROJECT_NAME} PUBLIC $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,ITA_SAMPLER_EXPORT,ITA_SAMPLER_STATIC>
)
# Required compiler features
target_compile_features (${PROJECT_NAME} PUBLIC cxx_std_11)

# If build out of ITACoreLibs project, add parent folder "ITACoreLibs"
if (NOT CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	set_property (TARGET ${PROJECT_NAME} PROPERTY FOLDER "ITACoreLibs")
endif ()

# Organize sources in folders
groupsourcesbyfolder (${PROJECT_NAME})

# Install & export
packageProject (
	NAME ${PROJECT_NAME}
	VERSION ${PROJECT_VERSION}
	BINARY_DIR ${PROJECT_BINARY_DIR}
	INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include
	INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/ITASampler
	DEPENDENCIES "ITABase;ITADataSources"
	COMPATIBILITY ExactVersion
	NAMESPACE ${PROJECT_NAME}
	DISABLE_VERSION_SUFFIX YES
)

# Tests
if (ITA_SAMPLER_WITH_TESTS)
	add_subdirectory (tests)
endif ()
