set (CPM_DOWNLOAD_VERSION 0.32.2)
set (CPM_DOWNLOAD_LOCATION "${CMAKE_BINARY_DIR}/cmake/CPM_${CPM_DOWNLOAD_VERSION}.cmake")

if (NOT (EXISTS ${CPM_DOWNLOAD_LOCATION}))
	message (STATUS "Downloading CPM.cmake")
	file (DOWNLOAD https://github.com/TheLartians/CPM.cmake/releases/download/v${CPM_DOWNLOAD_VERSION}/CPM.cmake
		  ${CPM_DOWNLOAD_LOCATION}
	)
else (NOT (EXISTS ${CPM_DOWNLOAD_LOCATION}))
	message ("CPM already exists, do not need to download")
endif (NOT (EXISTS ${CPM_DOWNLOAD_LOCATION}))

include (${CPM_DOWNLOAD_LOCATION})

if (ITA_FFT_WITH_FFTW3)
	CPMAddPackage (
		NAME fftw
		URL http://fftw.org/fftw-3.3.9.tar.gz
		OPTIONS "BUILD_TESTS OFF" "ENABLE_FLOAT ON"
	)

	if (fftw_ADDED)
		target_include_directories (fftw3f PUBLIC $<BUILD_INTERFACE:${fftw_SOURCE_DIR}/api>)

		set_property (TARGET fftw3f PROPERTY FOLDER "external_libs")
	endif ()
endif ()
