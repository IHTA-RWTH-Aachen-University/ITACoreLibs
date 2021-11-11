cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (ITADSPTest)

# ######################################################################################################################

add_executable (ITADSP_pd_jet_engine ITADSP_pd_jet_engine.cpp)
target_link_libraries (ITADSP_pd_jet_engine PUBLIC ITADSP::ITADSP DSPFilters::DSPFilters)

set_property (TARGET ITADSP_pd_jet_engine PROPERTY FOLDER "Tests/ITADSP/pd")
set_property (TARGET ITADSP_pd_jet_engine PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

install (TARGETS ITADSP_pd_jet_engine RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################
