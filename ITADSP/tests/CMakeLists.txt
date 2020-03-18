cmake_minimum_required( VERSION 2.8 )

project( ITADSPTest )
list( APPEND CMAKE_MODULE_PATH "$ENV{VISTA_CMAKE_COMMON}" )
include( VistaCommon )


vista_use_package( ITABase REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITADSP REQUIRED FIND_DEPENDENCIES )
vista_use_package( ITADataSources REQUIRED FIND_DEPENDENCIES )


if( ITA_CORE_LIBS_BUILD_STATIC )
	add_definitions( -DITA_BASE_STATIC -DITA_DSP_STATIC -DITA_DATA_SOURCES_STATIC -DITA_CONVOLUTION_STATIC )
endif( )

if( ITA_VISTA_BUILD_STATIC )
	add_definitions( -DVISTATOOLS_STATIC -DVISTABASE_STATIC -DVISTAMATH_STATIC -DVISTAASPECTS_STATIC -DVISTAINTERPROCCOMM_STATIC )
endif( )

add_subdirectory( "vdl" )
add_subdirectory( "filtering" )
add_subdirectory( "generators" )

if( ITA_DSP_WITH_INTEL_MKL_SUPPORT )
	add_subdirectory( "mkl" )
endif( )

if( DSPFILTERS_FOUND OR TRUE )
	add_subdirectory( "dspfilters" )
endif( )

if( ITA_DSP_WITH_PURE_DATA OR TRUE )
	add_subdirectory( "pd" )
endif( )
