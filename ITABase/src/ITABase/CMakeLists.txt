target_sources (${LIB_TARGET} PRIVATE ITAProgress.cpp)

if (ITA_BASE_WITH_JSON_SUPPORT)
	target_sources (${LIB_TARGET} PRIVATE UtilsJSON.cpp)
endif ()

add_subdirectory (Math)
add_subdirectory (ISO9613)
