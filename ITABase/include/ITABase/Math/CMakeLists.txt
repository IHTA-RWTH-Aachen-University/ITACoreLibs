target_sources(${PROJECT_NAME}
    PRIVATE
    LinearAlgebra.h
    PiecewisePolynomial.h
    Spline.h
)

target_include_directories(ITABase PUBLIC ${CMAKE_CURRENT_LIST_DIR})

