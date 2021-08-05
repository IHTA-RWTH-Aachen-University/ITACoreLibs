# $Id:$

set( RelativeDir "include" )
set( RelativeSourceGroup "Header Files" )
set( SubDirs 
	ITABase
	ITAProfiler
)

set( DirFiles	
	ITAAudioSample.h
	ITABaseDefinitions.h
	ITABlockMath.h
	ITABufferedAudioFileWriter.h
	ITAClock.h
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
	ITAInterpolation.h
	ITAISO9613.h
	ITALog.h
	ITAMagnitudeSpectrum.h
	ITAMultichannelFiniteImpulseResponse.h
	ITANumericUtils.h
	ITASampleBuffer.h
	ITASampleFrame.h
	ITASampleTypeConversion.h
	ITASimpleConvolution.h
	ITASpectrum.h
	ITAStopWatch.h
	ITAStringUtils.h
	ITAThirdOctaveMagnitudeSpectrum.h
	ITATimeSeriesAnalyzer.h
	ITATypes.h
	ITAUncopyable.h
	ITAWholeOctaveMagnitudeSpectrum.h
	ITAWinPCClock.h
)

# Win32 implementations
if( WIN32 )
	list( APPEND DirFiles
			ITAHPT.h
			ITAMutex.h
			ITATimer.h
		)
endif()

if( VSNDFILE_FOUND AND ITA_BASE_WITH_SNDFILE  )
	list( APPEND DirFiles
		ITAAudiofileCommon.h
		ITAAudiofileReader.h
		ITAAudiofileWriter.h
		)
endif()

if( VSAMPLERATE_FOUND AND ITA_BASE_WITH_SAMPLERATE )
	list( APPEND DirFiles ITAAudioSample.h )
endif( )

if( ITA_BASE_WITH_OLD_ATOMICS )
	list( APPEND DirFiles
			ITAAtomicOps.h
			ITAAtomicPrimitives.h
		)
endif()

if( ITA_BASE_WITH_OLD_RAVEN_OPS )
	list( APPEND DirFiles ITAOps.h )
endif()

if( VPCRE_FOUND AND ITA_BASE_WITH_REGULAR_EXPRESSIONS )
	list( APPEND DirFiles ITAASCIITable.h )
endif()

if( ITA_BASE_WITH_CONFIG_OLD_IMPL AND NOT ITA_BASE_WITH_CONFIG_SIMPLE_INI )
	list( APPEND DirFiles ITAConfigUtils.h )
endif()


set( DirFiles_SourceGroup "${RelativeSourceGroup}" )

set( LocalSourceGroupFiles  )
foreach( File ${DirFiles} )
	list( APPEND LocalSourceGroupFiles "${RelativeDir}/${File}" )
	list( APPEND ProjectSources "${RelativeDir}/${File}" )
endforeach()
source_group( ${DirFiles_SourceGroup} FILES ${LocalSourceGroupFiles} )

set( SubDirFiles "" )
foreach( Dir ${SubDirs} )
	list( APPEND SubDirFiles "${RelativeDir}/${Dir}/_SourceFiles.cmake" )
endforeach()

foreach( SubDirFile ${SubDirFiles} )
	include( ${SubDirFile} )
endforeach()

