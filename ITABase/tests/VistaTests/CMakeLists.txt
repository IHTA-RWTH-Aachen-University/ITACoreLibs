cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (VistaTests)

add_executable (VistaTickerTest VistaTickerTest.cpp)
target_link_libraries (VistaTickerTest PUBLIC vista::vista_inter_proc_comm)

set_property (TARGET VistaTickerTest PROPERTY FOLDER "Tests/Vista")
set_property (TARGET ${PROJECT_NAME} PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

install (TARGETS VistaTickerTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################

add_executable (VistaNetIPTest VistaNetIPTest.cpp)
target_link_libraries (VistaNetIPTest PUBLIC vista::vista_inter_proc_comm)

set_property (TARGET VistaNetIPTest PROPERTY FOLDER "Tests/Vista")
set_property (TARGET ${PROJECT_NAME} PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

install (TARGETS VistaNetIPTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################
