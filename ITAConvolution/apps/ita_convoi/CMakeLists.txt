cmake_minimum_required (VERSION 3.14 FATAL_ERROR)

project (ita_convoi)

add_executable (${PROJECT_NAME} ita_convoi.cpp)
target_link_libraries (${PROJECT_NAME} PUBLIC ITAConvolution::ITAConvolution ITADataSources::ITADataSources)

target_compile_features (${PROJECT_NAME} PUBLIC cxx_std_11)

if (NOT WIN32)
	target_link_libraries (${PROJECT_NAME} PUBLIC ncurses)
endif ()

set_property (TARGET ita_convoi PROPERTY FOLDER "Apps/ITAConvolution")

install (TARGETS ita_convoi RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
