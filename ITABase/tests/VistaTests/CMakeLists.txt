cmake_minimum_required (VERSION 3.14 FATAL_ERROR)

project (VistaTests)

add_executable (VistaTickerTest VistaTickerTest.cpp)
target_link_libraries (VistaTickerTest PUBLIC vista::vista_inter_proc_comm)

set_property (TARGET VistaTickerTest PROPERTY FOLDER "Tests/Vista")

install (TARGETS VistaTickerTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################

add_executable (VistaNetIPTest VistaNetIPTest.cpp)
target_link_libraries (VistaNetIPTest PUBLIC vista::vista_inter_proc_comm)

set_property (TARGET VistaNetIPTest PROPERTY FOLDER "Tests/Vista")

install (TARGETS VistaNetIPTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################
