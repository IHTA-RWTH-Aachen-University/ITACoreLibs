target_sources(${PROJECT_NAME}
    PRIVATE
    ITAASCIITable.h
    ITAAtomicOps.h
    ITAAtomicPrimitives.h
    ITAAudiofileCommon.h
    ITAAudiofileReader.h
    ITAAudiofileWriter.h
    ITAAudioSample.h
    ITABaseDefinitions.h
    ITABlockMath.h
    ITABufferedAudioFileWriter.h
    ITAClock.h
    ITAConfigUtils.h
    ITAConstants.h
    ITACriticalSection.h
    ITADataLog.h
    ITADebug.h
    ITAEndianness.h
    ITAException.h
    ITAFade.h
    ITAFastMath.h
    ITAFileSystemUtils.h
    ITAFiniteImpulseResponse.h
    ITAFunctors.h
    ITAHDFTSpectra.h
    ITAHDFTSpectrum.h
    ITAHPT.h
    ITAInterpolation.h
    ITAISO9613.h
    ITALog.h
    ITAMagnitudeSpectrum.h
    ITAMultichannelFiniteImpulseResponse.h
    ITAMutex.h
    ITANumericUtils.h
    ITAOps.h
    ITAPosixRealtimeClock.h
    ITASampleBuffer.h
    ITASampleFrame.h
    ITASampleTypeConversion.h
    ITASimpleConvolution.h
    ITASpectrum.h
    ITAStopWatch.h
    ITAStringUtils.h
    ITAThirdOctaveMagnitudeSpectrum.h
    ITATimer.h
    ITATimeSeriesAnalyzer.h
    ITATypes.h
    ITAUncopyable.h
    ITAWholeOctaveMagnitudeSpectrum.h
    ITAWinPCClock.h
)

target_include_directories( ITABase PUBLIC ${CMAKE_CURRENT_LIST_DIR} )

add_subdirectory( ITABase )
add_subdirectory( ITAProfiler )