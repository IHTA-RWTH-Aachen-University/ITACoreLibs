if (TBB_DIR)
	unset (TBB_DIR CACHE)
endif ()

CPMAddPackage (
	NAME tbb
	GITHUB_REPOSITORY oneapi-src/oneTBB
	GIT_TAG v2021.3.0
	PATCH_COMMAND ${CMAKE_COMMAND} "-DTBB_SOURCE_DIR=<SOURCE_DIR>" -P "${CMAKE_CURRENT_LIST_DIR}/PatchOneTBB.cmake"
	OPTIONS "TBB_TEST OFF" "TBBMALLOC_BUILD OFF" "TBB_FIND_PACKAGE OFF" "TBB_STRICT OFF"
)

if (tbb_ADDED)
	# Allocator targets are optional (TBBMALLOC_BUILD is disabled above).
	set (_tbb_targets tbb)
	foreach (_target tbbmalloc tbbmalloc_proxy)
		if (TARGET ${_target})
			list (APPEND _tbb_targets ${_target})
		endif ()
	endforeach ()
	set_target_properties (${_tbb_targets} PROPERTIES FOLDER "external_libs")

	# TBB sets all output directories for debug/release so we must overwrite them
	if (WIN32)
		if (CMAKE_PDB_OUTPUT_DIRECTORY)
			set (_pdb_dir ${CMAKE_PDB_OUTPUT_DIRECTORY})
		else ()
			set (_pdb_dir ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
		endif ()
		set_target_properties (
			${_tbb_targets}
			PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
					   RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
					   RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
					   RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
					   RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
					   ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}
					   ARCHIVE_OUTPUT_DIRECTORY_DEBUG ${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}
					   ARCHIVE_OUTPUT_DIRECTORY_RELEASE ${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}
					   ARCHIVE_OUTPUT_DIRECTORY_RELWITHDEBINFO ${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}
					   ARCHIVE_OUTPUT_DIRECTORY_MINSIZEREL ${CMAKE_ARCHIVE_OUTPUT_DIRECTORY}
					   LIBRARY_OUTPUT_DIRECTORY ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}
					   LIBRARY_OUTPUT_DIRECTORY_DEBUG ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}
					   LIBRARY_OUTPUT_DIRECTORY_RELEASE ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}
					   LIBRARY_OUTPUT_DIRECTORY_RELWITHDEBINFO ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}
					   LIBRARY_OUTPUT_DIRECTORY_MINSIZEREL ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}
					   PDB_OUTPUT_DIRECTORY ${_pdb_dir}
					   PDB_OUTPUT_DIRECTORY_DEBUG ${_pdb_dir}
					   PDB_OUTPUT_DIRECTORY_RELEASE ${_pdb_dir}
					   PDB_OUTPUT_DIRECTORY_RELWITHDEBINFO ${_pdb_dir}
					   PDB_OUTPUT_DIRECTORY_MINSIZEREL ${_pdb_dir}
		)

		# tbb sets the linker flags directly via the properties instead of via target_link_options. When the source path
		# contains spaces, the linker cannot handle this. This we need to add quotes around these manually here so that
		# this error does not occur.
		foreach (_target IN LISTS _tbb_targets)
			get_target_property (_tmp ${_target} LINK_FLAGS)
			if (_tmp)
				set_target_properties (${_target} PROPERTIES LINK_FLAGS "")
				target_link_options (${_target} PRIVATE ${_tmp})
			endif ()
		endforeach ()

		unset (_tmp)
		unset (_pdb_dir)
	endif ()
endif ()

unset (_target)
unset (_tbb_targets)
