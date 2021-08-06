target_sources(${PROJECT_NAME}
    PRIVATE
    ITAProgress.h
    ITAStatistics.h
    UtilsJSON.h
)

target_include_directories(ITABase PUBLIC ${CMAKE_CURRENT_LIST_DIR})

add_subdirectory( Math )

