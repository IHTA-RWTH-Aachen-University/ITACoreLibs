cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

project (ITACTCTest)

# ######################################################################################################################

if (ITA_CTC_WITH_N_CTC)

	add_executable (NCTC_CTCFilterTest NCTC_CTCFilterTest.cpp)
	target_link_libraries (NCTC_CTCFilterTest PUBLIC ITACTC::ITACTC ITAFFT::ITAFFT DAFF)

	set_property (TARGET NCTC_CTCFilterTest PROPERTY FOLDER "Tests/ITACTC")
	set_property (TARGET NCTC_CTCFilterTest PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

	install (TARGETS NCTC_CTCFilterTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

	# ##################################################################################################################

	# This test requires a DSMBCConvolver (?) convolver. I do not know where it comes from.

	# add_executable( NCTC_OnlineTest NCTC_OnlineTest.cpp )

	# target_link_libraries( NCTC_OnlineTest PUBLIC ITACTC::ITACTC ITAFFT::ITAFFT DAFF ITADataSources::ITADataSources
	# ITAConvolution::ITAConvolution)

	# set_property( TARGET NCTC_OnlineTest PROPERTY FOLDER "Tests/ITACTC" ) set_property (TARGET NCTC_OnlineTest
	# PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

	# install (TARGETS NCTC_OnlineTest RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

endif (ITA_CTC_WITH_N_CTC)
