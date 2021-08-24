cmake_minimum_required (VERSION 3.14 FATAL_ERROR)

project (ITAConvolutionProfilers)

# ######################################################################################################################

add_executable (ITANUPCProfiler ITANUPCProfiler.cpp)
target_link_libraries (ITANUPCProfiler ITAConvolution::ITAConvolution)

set_property (TARGET ITANUPCProfiler PROPERTY FOLDER "Profilers/ITAConvolution")

install (TARGETS ITANUPCProfiler RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
