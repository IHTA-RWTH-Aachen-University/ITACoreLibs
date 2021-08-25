cmake_minimum_required (VERSION 3.14 FATAL_ERROR)

project (ITADSPTest)

# ######################################################################################################################

add_executable (ITADSP_BM_SIMO_VDL ITADSP_BM_SIMO_VDL.cpp)
target_link_libraries (ITADSP_BM_SIMO_VDL PUBLIC ITADSP::ITADSP ITADataSources::ITADataSources)

set_property (TARGET ITADSP_BM_SIMO_VDL PROPERTY FOLDER "Benchmarks/ITADSP")

install (TARGETS ITADSP_BM_SIMO_VDL RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################
