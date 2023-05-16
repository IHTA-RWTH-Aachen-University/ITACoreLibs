target_sources (
	${LIB_TARGET}
	PRIVATE ITAAudiofileCommon.cpp
			ITABlockMath.cpp
			ITAClock.cpp
			ITAConfigUtils.cpp
			ITACriticalSection.cpp
			ITACriticalSectionImpl.h
			ITACriticalSectionPosixImpl.h
			ITACriticalSectionWin32Impl.h
			ITADebug.cpp
			ITAEndianness.cpp
			ITAException.cpp
			ITAFade.cpp
			ITAFileSystemUtils.cpp
			ITAISO9613.cpp
			ITAMagnitudeSpectrum.cpp
			ITANumericUtils.cpp
			ITASampleTypeConversion.cpp
			ITASimpleConvolution.cpp
			ITASpectrum.cpp
			ITAStopWatch.cpp
			ITATypes.cpp
			ITAWinPCClock.cpp
)

if (WIN32) # Win32 implementations
	target_sources (${LIB_TARGET} PRIVATE ITAHPT.cpp ITAMutex.cpp ITATimer.cpp)
else ()
	add_subdirectory (simpleini)
	target_sources (${LIB_TARGET} PRIVATE ITAPosixRealtimeClock.cpp)
	target_compile_definitions (${LIB_TARGET} PRIVATE USE_SIMPLEINI)
endif ()

if (TARGET SndFile::sndfile AND ITA_BASE_WITH_SNDFILE)
	target_sources (
		${LIB_TARGET}
		PRIVATE ITAAudiofileReader.cpp
				ITAAudiofileWriter.cpp
				ITABufferedAudioFileWriter.cpp
				ITAHDFTSpectra.cpp
				ITAHDFTSpectrum.cpp
				ITASampleBuffer.cpp
				ITASampleFrame.cpp
				ITAFiniteImpulseResponse.cpp
				ITAInterpolation.cpp
				ITAMultichannelFiniteImpulseResponse.cpp
				libsndfileAudiofileReader.cpp
				libsndfileAudiofileWriter.cpp
				libsndfileAudiofileReader.h
				libsndfileAudiofileWriter.h
	)
	target_compile_definitions (${LIB_TARGET} PRIVATE ITABASE_WITH_SNDFILE)

	if (TARGET SampleRate::samplerate AND ITA_BASE_WITH_SAMPLERATE)
		target_sources (${LIB_TARGET} PRIVATE ITAAudioSample.cpp)
	endif ()
endif ()

if (VIPP_FOUND AND ITA_BASE_WITH_FASTMATH_IPP)
	target_sources (${LIB_TARGET} PRIVATE ITAFastMathImplIPP.cpp)
elseif (ITA_BASE_WITH_FASTMATH_ASSEMBLER) # not recommended
	target_sources (${LIB_TARGET} PRIVATE ITAFastMathImplAssembler.cpp)
else ()
	target_sources (${LIB_TARGET} PRIVATE ITAFastMathImpl.cpp)
endif ()

if (ITA_BASE_WITH_OLD_ATOMICS)
	if (WIN32)
		target_sources (${LIB_TARGET} PRIVATE ITAAtomicOpsWin32Impl.cpp)
	else ()
		target_sources (${LIB_TARGET} PRIVATE ITAAtomicOpsGCCBuiltinsImpl.cpp)
	endif ()
endif ()

if (ITA_BASE_WITH_OLD_RAVEN_OPS)
	target_sources (${LIB_TARGET} PRIVATE ITAOps.cpp)
endif ()

if (TARGET pcre::pcrecpp AND ITA_BASE_WITH_REGULAR_EXPRESSIONS)
	target_sources (${LIB_TARGET} PRIVATE ITAStringUtilsPCRE.cpp ITAASCIITable.cpp)
	target_compile_definitions (${LIB_TARGET} PRIVATE PCRE_STATIC)
else ()
	target_sources (${LIB_TARGET} PRIVATE ITAStringUtils.cpp)
endif ()

if (ITA_BASE_WITH_CONFIG_OLD_IMPL AND NOT ITA_BASE_WITH_CONFIG_SIMPLE_INI)
	target_sources (${LIB_TARGET} PRIVATE ITAConfigUtils.cpp ITAConfigUtilsWin32Impl.cpp)
else ()
	add_subdirectory (simpleini)
	target_sources (${LIB_TARGET} PRIVATE ITAConfigUtilsSimpleIniImpl.cpp)
	target_compile_definitions (${LIB_TARGET} PRIVATE USE_SIMPLEINI)
endif ()

add_subdirectory (ITABase)
