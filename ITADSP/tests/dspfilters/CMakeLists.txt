cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (ITADSPTest)

# ######################################################################################################################

add_executable (NativeDspFiltersTest NativeDspFiltersTest.cpp)
target_link_libraries (NativeDspFiltersTest PUBLIC ITADSP::ITADSP DSPFilters::DSPFilters)

set_property (TARGET NativeDspFiltersTest PROPERTY FOLDER "Tests/ITADSP/dspfilters")

install (TARGETS NativeDspFiltersTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################
