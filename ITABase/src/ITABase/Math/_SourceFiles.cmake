# $Id:$

set( RelativeDir "src/ITABase/Math" )
set( RelativeSourceGroup "Source Files\\ITABase\\Math" )
set( SubDirs )

set( DirFiles	
	LinearAlgebra.cpp
	PiecewisePolynomial.cpp
	Spline.cpp
	Triangulation.cpp
)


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

