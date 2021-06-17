# $Id:$

set( RelativeDir "include/ITABase" )
set( RelativeSourceGroup "Header Files\\ITABase" )
set( SubDirs Math )

set( DirFiles	
	ITAProgress.h
	ITAStatistics.h
)

if( ITA_BASE_WITH_JSON_SUPPORT )
	list( APPEND DirFiles UtilsJSON.h )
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

