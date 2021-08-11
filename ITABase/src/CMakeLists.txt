target_sources(${PROJECT_NAME}
    PRIVATE
    ITAAudiofileCommon.cpp
    ITABlockMath.cpp
    ITAClock.cpp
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
    ITALog.cpp
    ITAMagnitudeSpectrum.cpp
    ITANumericUtils.cpp
    ITASampleTypeConversion.cpp
    ITASimpleConvolution.cpp
    ITASpectrum.cpp
    ITAStopWatch.cpp
    ITATypes.cpp
    ITAWinPCClock.cpp
)


if( WIN32 ) # Win32 implementations
    target_sources( ${PROJECT_NAME}
        PRIVATE
        ITAHPT.cpp
        ITAMutex.cpp
        ITATimer.cpp
    )
else( )
    add_subdirectory( simpleini )
    target_sources( ${PROJECT_NAME}
        PRIVATE
        ITAPosixRealtimeClock.cpp
        ITAConfigUtilsSimpleIniImpl.cpp
    )
    target_compile_definitions( ${PROJECT_NAME} 
        PRIVATE
        USE_SIMPLEINI
    )
endif( )

find_package(sndfile)
if( sndfile_FOUND AND ITA_BASE_WITH_SNDFILE )
    target_sources( ${PROJECT_NAME}
        PRIVATE
        ITAAudiofileReader.cpp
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
    target_compile_definitions( ${PROJECT_NAME} 
        PRIVATE
        ITABASE_WITH_SNDFILE
    )

    find_package(samplerate)
    if( samplerate_FOUND AND ITA_BASE_WITH_SAMPLERATE )
        target_sources( ${PROJECT_NAME}
            PRIVATE
            ITAAudioSample.cpp
        )
    endif( )
endif()

if( VIPP_FOUND AND ITA_BASE_WITH_FASTMATH_IPP )
    target_sources( ${PROJECT_NAME}
        PRIVATE
        ITAFastMathImplIPP.cpp
    )
elseif( ITA_BASE_WITH_FASTMATH_ASSEMBLER ) # not recommended
    target_sources( ${PROJECT_NAME}
        PRIVATE
        ITAFastMathImplAssembler.cpp
    )
else( )
    target_sources( ${PROJECT_NAME}
        PRIVATE  
        ITAFastMathImpl.cpp
    )
endif( )

if( ITA_BASE_WITH_OLD_ATOMICS )
    if( WIN32 )
        target_sources( ${PROJECT_NAME}
            PRIVATE
            ITAAtomicOpsWin32Impl.cpp
        )
    else( )
        target_sources( ${PROJECT_NAME}
            PRIVATE
            ITAAtomicOpsGCCBuiltinsImpl.cpp
        )
    endif( )
endif()

if( ITA_BASE_WITH_OLD_RAVEN_OPS )
    target_sources( ${PROJECT_NAME}
        PRIVATE
        ITAOps.cpp
        )
endif()

if( VPCRE_FOUND AND ITA_BASE_WITH_REGULAR_EXPRESSIONS )
    target_sources( ${PROJECT_NAME}
        PRIVATE
        ITAStringUtilsPCRE.cpp
        ITAASCIITable.cpp
    )
    target_compile_definitions( ${PROJECT_NAME} 
        PRIVATE
        PCRE_STATIC
    )
else( )
    target_sources( ${PROJECT_NAME}
        PRIVATE
        ITAStringUtils.cpp
    )
endif( )

if( ITA_BASE_WITH_CONFIG_OLD_IMPL AND NOT ITA_BASE_WITH_CONFIG_SIMPLE_INI )
    target_sources( ${PROJECT_NAME}
        PRIVATE
        ITAConfigUtils.cpp
        ITAConfigUtilsWin32Impl.cpp
    )
endif()

add_subdirectory( ITABase )

if ( ITA_BASE_WITH_JSON_SUPPORT )
    add_subdirectory( ITAProfiler )
endif()