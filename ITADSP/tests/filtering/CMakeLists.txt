cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (ITADSPFilteringTest)

# ######################################################################################################################

add_executable (ITADSPThirdOctaveFilterbankTest ITADSPThirdOctaveFilterbankTest.cpp)
target_link_libraries (ITADSPThirdOctaveFilterbankTest PUBLIC ITADSP::ITADSP)

set_property (TARGET ITADSPThirdOctaveFilterbankTest PROPERTY FOLDER "Tests/ITADSP/filtering")

install (TARGETS ITADSPThirdOctaveFilterbankTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ######################################################################################################################

add_subdirectory (iir)
