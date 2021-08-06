target_sources(${PROJECT_NAME}
    PRIVATE
    LinearAlgebra.h
    PiecewisePolynomial.h
    Spline.h
)

file(RELATIVE_PATH INCLUDE_PATH ${PROJECT_SOURCE_DIR} ${CMAKE_CURRENT_LIST_DIR})
target_include_directories( ${PROJECT_NAME} 
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:INCLUDE_PATH>)

