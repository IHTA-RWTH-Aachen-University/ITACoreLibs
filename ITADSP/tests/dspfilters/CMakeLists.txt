cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (ITADSPTest)

# ######################################################################################################################

add_executable (NativeDspFiltersTest NativeDspFiltersTest.cpp)
target_link_libraries (NativeDspFiltersTest PUBLIC ITADSP::ITADSP DSPFilters::DSPFilters)

set_property (TARGET NativeDspFiltersTest PROPERTY FOLDER "Tests/ITADSP/dspfilters")
set_property (TARGET NativeDspFiltersTest PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

install (TARGETS NativeDspFiltersTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################
