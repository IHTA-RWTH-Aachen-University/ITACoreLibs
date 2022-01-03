cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (ITADSPGeneratorsTest)

# ######################################################################################################################

add_executable (ITADSPIIRFilterGeneratorTest ITADSPIIRFilterGeneratorTest.cpp)
target_link_libraries (ITADSPIIRFilterGeneratorTest PUBLIC ITADSP::ITADSP ITADataSources::ITADataSources)

set_property (TARGET ITADSPIIRFilterGeneratorTest PROPERTY FOLDER "Tests/ITADSP/generators")
set_property (
	TARGET ITADSPIIRFilterGeneratorTest PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)

install (TARGETS ITADSPIIRFilterGeneratorTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################

if (ITA_BASE_WITH_JSON_SUPPORT)

	add_executable (ITADSPThirdOctaveFilterGeneratorFIRTest ITADSPThirdOctaveFilterGeneratorFIRTest.cpp)
	target_link_libraries (ITADSPThirdOctaveFilterGeneratorFIRTest PUBLIC ITADSP::ITADSP)

	set_property (TARGET ITADSPThirdOctaveFilterGeneratorFIRTest PROPERTY FOLDER "Tests/ITADSP/generators")
	set_property (
		TARGET ITADSPThirdOctaveFilterGeneratorFIRTest PROPERTY VS_DEBUGGER_WORKING_DIRECTORY
																${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
	)

	install (TARGETS ITADSPThirdOctaveFilterGeneratorFIRTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

endif ()

# ######################################################################################################################
