cmake_minimum_required( VERSION 2.8 )

if( NOT ITACTC_COMMON_BUILD )

	project( ITACTCTest )
	list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
	include( VistaCommon )
	
endif()


vista_use_package( ITABase REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITACTC REQUIRED FIND_DEPENDENCIES )
vista_use_package( OpenDAFF REQUIRED FIND_DEPENDENCIES )


if( ITA_CORE_LIBS_BUILD_STATIC AND DEFINED ITA_CORE_LIBS_BUILD_STATIC )
	add_definitions( -DITA_BASE_STATIC -DITA_CTC_STATIC )
endif( ITA_CORE_LIBS_BUILD_STATIC AND DEFINED ITA_CORE_LIBS_BUILD_STATIC  )

if( ITA_VISTA_BUILD_STATIC AND DEFINED ITA_VISTA_BUILD_STATIC )
	add_definitions( -DVISTATOOLS_STATIC -DVISTABASE_STATIC -DVISTAMATH_STATIC -DVISTAASPECTS_STATIC -DVISTAINTERPROCCOMM_STATIC )
endif( ITA_VISTA_BUILD_STATIC AND DEFINED ITA_VISTA_BUILD_STATIC )


if( ITA_CTC_WITH_N_CTC )

	add_executable( NCTC_CTCFilterTest NCTC_CTCFilterTest.cpp )
	target_link_libraries( NCTC_CTCFilterTest ${VISTA_USE_PACKAGE_LIBRARIES} )

	vista_configure_app( NCTC_CTCFilterTest )
	vista_install( NCTC_CTCFilterTest )
	vista_create_default_info_file( NCTC_CTCFilterTest )

	set_property( TARGET NCTC_CTCFilterTest PROPERTY FOLDER "ITACoreLibs/Tests/ITACTC" )
	

	#add_executable( NCTC_OnlineTest NCTC_OnlineTest.cpp )
	#target_link_libraries( NCTC_OnlineTest ${VISTA_USE_PACKAGE_LIBRARIES} )

	#vista_configure_app( NCTC_OnlineTest )
	#vista_install( NCTC_OnlineTest )
	#vista_create_default_info_file( NCTC_OnlineTest )

	#set_property( TARGET NCTC_OnlineTest PROPERTY FOLDER "ITACoreLibs/Tests/ITACTC" )

endif( ITA_CTC_WITH_N_CTC )

