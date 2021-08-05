# $Id:$

set( RelativeDir "src" )
set( RelativeSourceGroup "Source Files" )
set( SubDirs 
	ITABase
	ITAProfiler
)

set( DirFiles	
	ITABlockMath.cpp
	ITABufferedAudioFileWriter.cpp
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
	ITAFiniteImpulseResponse.cpp
	ITAHDFTSpectra.cpp
	ITAHDFTSpectrum.cpp
	ITAInterpolation.cpp
	ITAISO9613.cpp
	ITALog.cpp
	ITAMagnitudeSpectrum.cpp
	ITAMultichannelFiniteImpulseResponse.cpp
	ITANumericUtils.cpp
	ITASampleBuffer.cpp
	ITASampleFrame.cpp
	ITASampleTypeConversion.cpp
	ITASimpleConvolution.cpp
	ITASpectrum.cpp
	ITAStopWatch.cpp
	ITATypes.cpp
	ITAWinPCClock.cpp
)

# Win32 implementations
if( WIN32 )
	list( APPEND DirFiles
			ITAHPT.cpp
			ITAMutex.cpp
			ITATimer.cpp
		)
else( )
	list( APPEND SubDirs simpleini )
	list( APPEND DirFiles
		ITAPosixRealtimeClock.cpp
		ITAConfigUtilsSimpleIniImpl.cpp
		)
endif( )

if( VSNDFILE_FOUND AND ITA_BASE_WITH_SNDFILE  )
	list( APPEND DirFiles
		ITAAudiofileCommon.cpp
		ITAAudiofileReader.cpp
		ITAAudiofileWriter.cpp
		libsndfileAudiofileReader.cpp
		libsndfileAudiofileWriter.cpp
		)
endif()

if( VSAMPLERATE_FOUND AND ITA_BASE_WITH_SAMPLERATE )
	list( APPEND DirFiles ITAAudioSample.cpp )
endif( )

if( VIPP_FOUND AND ITA_BASE_WITH_FASTMATH_IPP )
	list( APPEND DirFiles  ITAFastMathImplIPP.cpp )
elseif( ITA_BASE_WITH_FASTMATH_ASSEMBLER )
	list( APPEND DirFiles  ITAFastMathImplAssembler.cpp ) # not recommended
else( )
	list( APPEND DirFiles  ITAFastMathImpl.cpp )
endif( )

if( ITA_BASE_WITH_OLD_ATOMICS )
	if( WIN32 )
		list( APPEND DirFiles  ITAAtomicOpsWin32Impl.cpp )
	else( )
		list( APPEND DirFiles ITAAtomicOpsGCCBuiltinsImpl.cpp )
	endif( )
endif()

if( ITA_BASE_WITH_OLD_RAVEN_OPS )
	list( APPEND DirFiles ITAOps.cpp )
endif()

if( VPCRE_FOUND AND ITA_BASE_WITH_REGULAR_EXPRESSIONS )
	list( APPEND DirFiles
		ITAStringUtilsPCRE.cpp
		ITAASCIITable.cpp
	)
else( )
	list( APPEND DirFiles ITAStringUtils.cpp )
endif( )

if( ITA_BASE_WITH_CONFIG_OLD_IMPL AND NOT ITA_BASE_WITH_CONFIG_SIMPLE_INI )
	list( APPEND DirFiles
		ITAConfigUtils.cpp
		ITAConfigUtilsWin32Impl.cpp
	)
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

