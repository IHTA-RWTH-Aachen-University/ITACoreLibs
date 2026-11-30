target_sources (${LIB_TARGET} PRIVATE ITAProgress.h ITAStatistics.h)

if (ITA_BASE_WITH_JSON_SUPPORT)
	target_sources (${LIB_TARGET} PRIVATE UtilsJSON.h)
endif ()

add_subdirectory (Math)
add_subdirectory (ISO9613)
