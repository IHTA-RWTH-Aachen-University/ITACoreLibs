cmake_minimum_required( VERSION 2.8 )

project( ITACTC )

list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )

# dependencies
vista_use_package( VistaCoreLibs REQUIRED COMPONENTS VistaBase VistaTools VistaAspects VistaInterProcComm FIND_DEPENDENCIES )
vista_use_package( ITABase REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITAFFT REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITADataSources REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITAConvolution REQUIRED FIND_DEPENDENCIES )
vista_use_package( OpenDAFF REQUIRED )

if( NOT DEFINED ITA_CTC_WITH_DUAL_CTC )
	set( ITA_CTC_WITH_DUAL_CTC OFF CACHE BOOL "Build support for Crosstalk-Cancellation with arbitrary loudspeaker number and pose" )
endif( )

if( NOT DEFINED ITA_CTC_WITH_N_CTC )
	set( ITA_CTC_WITH_N_CTC ON CACHE BOOL "Build support for two-loudspeaker Crosstalk-Cancellation (deprecated)" )
endif( )

if( NOT DEFINED ITA_CTC_WITH_QUAD_CTC )
	set( ITA_CTC_WITH_QUAD_CTC OFF CACHE BOOL "Build support for quad-loudspeaker Crosstalk-Cancellation (deprecated)" )
endif( )

if( NOT DEFINED ITA_CTC_NCTC_EXPORT_FILTER_TO_HARDDRIVE )
	set( ITA_CTC_NCTC_EXPORT_FILTER_TO_HARDDRIVE OFF CACHE BOOL "Export HRIR input,, intermediate results and final CTC filter set to harddrive (as multi-channel WAV files)" )
endif( )


# includes
include_directories( "include" )


# sources
set( ITACTCHeader "include/ITACTCDefinitions.h" )
set( ITACTCSources )

if( ITA_CTC_WITH_DUAL_CTC )
	set( ITACTCHeader "${ITACTCHeader}"	"include/ITADualCTC.h" "include/ITADualCTCStreamFilter.h" )
	set( ITACTCSources "${ITACTCSources}" "src/ITADualCTC.cpp" "src/ITADualCTCStreamFilter.cpp" )
endif( )
if( ITA_CTC_WITH_N_CTC )
	set( ITACTCHeader "${ITACTCHeader}"	"include/ITANCTC.h" "include/ITANCTCStreamFilter.h" )
	set( ITACTCSources "${ITACTCSources}" "src/ITANCTC.cpp" "src/ITANCTCStreamFilter.cpp" )
endif( )
if( ITA_CTC_WITH_QUAD_CTC )
	set( ITACTCHeader "${ITACTCHeader}"	"include/ITAQuadCTC.h" "include/ITAQuadCTCStreamFilter.h" )
	set( ITACTCSources "${ITACTCSources}" "src/ITAQuadCTC.cpp" "src/ITAQuadCTCStreamFilter.cpp" )
endif( )

if( ITA_CTC_NCTC_EXPORT_FILTER_TO_HARDDRIVE )
	add_definitions( -DNCTC_EXPORT_FILTER_TO_HARDDRIVE )
endif( )


# compiler settings
if( ITA_VISTA_BUILD_STATIC )
	add_definitions( -DVISTABASE_STATIC -DVISTAMATH_STATIC -DVISTAASPECTS_STATIC -DVISTATOOLS_STATIC -DVISTAINTERPROCCOMM_STATIC )
endif( )

if( BUILD_SHARED_LIBS )
	add_definitions( -DITA_CTC_EXPORT )
else( )
	add_definitions( -DITA_CTC_STATIC -DITA_CONVOLUTION_STATIC -DITA_FFT_STATIC -DITA_BASE_STATIC -DITA_DATA_SOURCES_STATIC )
endif( )

if( NOT WIN32 )
        add_definitions( -std=gnu++11)
endif( )


# linker
add_library( ITACTC ${ITACTCHeader} ${ITACTCSources} )
target_link_libraries( ITACTC ${VISTA_USE_PACKAGE_LIBRARIES} )


# configure
vista_configure_lib( ITACTC )
vista_install( ITACTC )
set( ITACTC_INCLUDE_OUTDIR "${CMAKE_CURRENT_SOURCE_DIR}/include" )
vista_create_cmake_configs( ITACTC )
vista_create_default_info_file( ITACTC )

set_property( TARGET ITACTC PROPERTY FOLDER "ITACoreLibs" )


# tests
if( ITA_CORE_LIBS_WITH_TESTS )
	set( ITACTC_COMMON_BUILD TRUE )
	add_subdirectory( "${CMAKE_CURRENT_SOURCE_DIR}/tests" )
endif( )
