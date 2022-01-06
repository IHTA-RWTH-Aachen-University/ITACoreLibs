cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (ITASamplerTest)

if (TARGET asio::asio AND ITA_DATA_SOURCES_WITH_INTEGRATED_ASIO)
	add_executable (DrumsOnKeyboard DrumsOnKeyboard.cpp)
	target_link_libraries (DrumsOnKeyboard PUBLIC ITASampler::ITASampler ITADataSources::ITADataSources)

	set_property (TARGET DrumsOnKeyboard PROPERTY FOLDER "Tests/ITASampler")
	set_property (TARGET DrumsOnKeyboard PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

	install (TARGETS DrumsOnKeyboard RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif ()

if (TARGET DAFF
	AND TARGET asio::asio
	AND ITA_DATA_SOURCES_WITH_INTEGRATED_ASIO
)
	add_executable (RainyDay RainyDay.cpp)
	target_link_libraries (RainyDay PUBLIC ITASampler::ITASampler ITADataSources::ITADataSources DAFF)

	set_property (TARGET RainyDay PROPERTY FOLDER "Tests/ITASampler")
	set_property (TARGET RainyDay PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

	install (TARGETS RainyDay RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif ()

add_executable (Tests Tests.cpp)
target_link_libraries (Tests PUBLIC ITASampler::ITASampler ITADataSources::ITADataSources)

set_property (TARGET Tests PROPERTY FOLDER "Tests/ITASampler")
set_property (TARGET Tests PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

install (TARGETS Tests RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
