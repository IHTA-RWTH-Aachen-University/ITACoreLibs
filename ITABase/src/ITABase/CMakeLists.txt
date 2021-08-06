target_sources(${PROJECT_NAME}
    PRIVATE
    ITAProgress.cpp
)

if( ITA_BASE_WITH_JSON_SUPPORT )
    target_sources( ${PROJECT_NAME}
        PRIVATE 
        UtilsJSON.cpp
    )
endif()

add_subdirectory( Math )