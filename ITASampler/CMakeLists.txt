cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

init_project ()

project (
	ITASampler
	VERSION 2025.0
	LANGUAGES CXX C
)

# Options
option (ITA_SAMPLER_WITH_TESTS "Build the tests for the library" OFF)

# Library
ihta_add_library (
	NAME ${PROJECT_NAME}
	SOURCES include/ITASampleClock.h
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
	NAMESPACE ${PROJECT_NAME}
	INSTALL_INCLUDE_DIR ITASampler
	IDE_FOLDER "ITACoreLibs"
	OUT_LIB LIB_TARGET
)

# Linking
target_link_libraries (${LIB_TARGET} PRIVATE ITABase::ITABase ITADataSources::ITADataSources)

# Definitions for Shared/Static
target_compile_definitions (
	${LIB_TARGET} PUBLIC $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,ITA_SAMPLER_EXPORT,ITA_SAMPLER_STATIC>
)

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
