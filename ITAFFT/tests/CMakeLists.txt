cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (ITAFFTTest)

add_executable (ITAFFTTest test.cpp)
target_link_libraries (ITAFFTTest PUBLIC ITAFFT::ITAFFT)

set_property (TARGET ITAFFTTest PROPERTY FOLDER "Tests/ITAFFT")

install (TARGETS ITAFFTTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
