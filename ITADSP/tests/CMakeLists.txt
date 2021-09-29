cmake_minimum_required (VERSION 3.20 FATAL_ERROR)

add_subdirectory (vdl)
add_subdirectory (filtering)
add_subdirectory (generators)
add_subdirectory (dspfilters)
add_subdirectory (pd)

if (ITA_DSP_WITH_INTEL_MKL_SUPPORT)
	message (WARNING "MKL support may not be completed yet")
	# add_subdirectory( mkl )
endif ()
