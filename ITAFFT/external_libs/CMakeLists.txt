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
