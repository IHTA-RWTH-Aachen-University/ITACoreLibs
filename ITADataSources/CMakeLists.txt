cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

init_project ()

project (
	ITADataSources
	VERSION 2025.0
	LANGUAGES CXX C
)

# External libs
add_subdirectory (external_libs)

# ---Options---
# Activate function cmake_dependent_option
include (CMakeDependentOption)

# This options are only visible if statement (second string) is true
cmake_dependent_option (ITA_DATA_SOURCES_WITH_INTEGRATED_ASIO "Build with ASIO support" ON "TARGET asio::asio" OFF)
cmake_dependent_option (
	ITA_DATA_SOURCES_WITH_INTEGRATED_PORTAUDIO "Build with Portaudio support" ON "TARGET portaudio" OFF
)
option (ITA_DATA_SOURCES_WITH_INTEGRATED_JACK
		"Build with JACK2 support (May require some addition to this CMake build)" OFF
)
cmake_dependent_option (
	ITA_DATA_SOURCES_WITH_NET_AUDIO "Build with NetAudio support" ON "TARGET vista::vista_inter_proc_comm" OFF
)
if (NOT TARGET vista::vista_inter_proc_comm)
	message (STATUS "ITADataSources: NetAudio disabled because vista::vista_inter_proc_comm is unavailable")
endif ()
option (ITA_DATA_SOURCES_NET_AUDIO_SHOW_TRAFFIC "Show a lot of traffic information with NetAudio (debugging only)" OFF)
mark_as_advanced (ITA_DATA_SOURCES_NET_AUDIO_SHOW_TRAFFIC)
option (ITA_DATA_SOURCES_WITH_APPS "Build the applications of the library" OFF)
option (ITA_DATA_SOURCES_WITH_TESTS "Build the tests for the library" OFF)
# ---END: Options---

# Library
ihta_add_library (
	NAME ${PROJECT_NAME}
	SOURCES include/ITABufferDataSink.h
			include/ITABufferDataSource.h
			include/ITADataSource.h
			include/ITADataSourceRealization.h
			include/ITADataSourcesDefinitions.h
			include/ITADataSourceDelegator.h
			include/ITAFileDataSink.h
			include/ITAFileDataSource.h
			include/ITAStreamDetector.h
			include/ITAStreamAmplifier.h
			include/ITAStreamFunctionGenerator.h
			include/ITAStreamModalSynthesizer.h
			include/ITAStreamMultiplier1N.h
			include/ITAStreamPatchBay.h
			include/ITAStreamProbe.h
			include/ITAStreamProperties.h
			include/ITAStreamYJunction.h
			include/ITAStreamInfo.h
			src/ITABufferDataSink.cpp
			src/ITABufferDataSource.cpp
			src/ITADataSource.cpp
			src/ITADataSourceRealization.cpp
			src/ITAFileDataSink.cpp
			src/ITAFileDataSource.cpp
			src/ITAStreamDetector.cpp
			src/ITAStreamAmplifier.cpp
			src/ITAStreamFunctionGenerator.cpp
			src/ITAStreamModalSynthesizer.cpp
			src/ITAStreamMultiplier1N.cpp
			src/ITAStreamPatchBay.cpp
			src/ITAStreamProbe.cpp
			src/ITAStreamProperties.cpp
			src/ITAStreamYJunction.cpp
			src/ITADataSourceUtils.cpp
	NAMESPACE ${PROJECT_NAME}
	INSTALL_INCLUDE_DIR ITADataSources
	IDE_FOLDER "ITACoreLibs"
	OUT_LIB LIB_TARGET
)

# Linking
target_link_libraries (${LIB_TARGET} PUBLIC ITABase::ITABase)
set (ITA_DATA_SOURCES_DEPENDENCIES "ITABase")

# ---Additional source files---
# Filter windows-only components
if (WIN32)
	target_sources (
		${LIB_TARGET} PRIVATE include/ITAStreamPump.h include/ITADataSourceUtils.h src/ITAStreamPump.cpp
							  src/ITADataSourceUtils.cpp
	)
endif ()

if (TARGET asiocommon AND ITA_DATA_SOURCES_WITH_INTEGRATED_ASIO)
	target_sources (${LIB_TARGET} PRIVATE include/ITAAsioInterface.h src/ITAAsioInterface.cpp)
	# todo: Try to make this dependency private
	target_link_libraries (${LIB_TARGET} PUBLIC asiocommon)
endif ()

if (TARGET portaudio AND ITA_DATA_SOURCES_WITH_INTEGRATED_PORTAUDIO)
	target_sources (${LIB_TARGET} PRIVATE include/ITAPortaudioInterface.h src/ITAPortaudioInterface.cpp)
	target_link_libraries (${LIB_TARGET} PRIVATE portaudio)
endif ()

if (VJACK_FOUND AND ITA_DATA_SOURCES_WITH_INTEGRATED_JACK)
	message (FATAL_ERROR "Building with Jack still has to be implemented.")
	list (APPEND ITADataSourcesHeader "include/ITAJACKInterface.h")
	list (APPEND ITADataSourcesSources "src/ITAJACKInterface.cpp")
endif ()

if (ITA_DATA_SOURCES_WITH_NET_AUDIO)
	# Public NetAudio headers expose ViSTA types.
	target_link_libraries (${LIB_TARGET} PUBLIC vista::vista_inter_proc_comm)
	list (APPEND ITA_DATA_SOURCES_DEPENDENCIES vista_inter_proc_comm)
	target_sources (
		${LIB_TARGET}
		PRIVATE include/ITANetAudioStream.h
				include/ITANetAudioSampleServer.h
				include/ITANetAudioStreamingServer.h
				src/ITANetAudioClient.cpp
				src/ITANetAudioClient.h
				src/ITANetAudioMessage.cpp
				src/ITANetAudioMessage.h
				src/ITANetAudioProtocol.h
				src/ITANetAudioServer.cpp
				src/ITANetAudioServer.h
				src/ITANetAudioStream.cpp
				src/ITANetAudioStreamingClient.cpp
				src/ITANetAudioStreamingClient.h
				src/ITANetAudioStreamingServer.cpp
	)
endif ()
# ---END: Additional source files---

# ---Compile definitions---
# Definitions for Shared/Static
target_compile_definitions (
	${LIB_TARGET} PUBLIC $<IF:$<BOOL:${BUILD_SHARED_LIBS}>,ITA_DATA_SOURCES_EXPORT,ITA_DATA_SOURCES_STATIC>
)

if (ITA_DATA_SOURCES_NET_AUDIO_SHOW_TRAFFIC)
	target_compile_definitions (${LIB_TARGET} PRIVATE NET_AUDIO_SHOW_TRAFFIC)
endif ()
# ---END: Compile definitions---

# Install & export
packageProject (
	NAME ${PROJECT_NAME}
	VERSION ${PROJECT_VERSION}
	BINARY_DIR ${PROJECT_BINARY_DIR}
	INCLUDE_DIR ${PROJECT_SOURCE_DIR}/include
	INCLUDE_DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/ITADataSources
	DEPENDENCIES "${ITA_DATA_SOURCES_DEPENDENCIES}"
	COMPATIBILITY ExactVersion
	NAMESPACE ${PROJECT_NAME}
	DISABLE_VERSION_SUFFIX YES
)

# Apps
if (ITA_DATA_SOURCES_WITH_APPS)
	add_subdirectory (apps/ita_whad)
endif ()

# Tests
if (ITA_DATA_SOURCES_WITH_TESTS)
	add_subdirectory (tests)
endif ()
