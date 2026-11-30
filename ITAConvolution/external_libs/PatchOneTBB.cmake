# FetchContent may run the patch step again after updating the checkout.
# Accept both the original source and a source tree that is already patched.
set (tbb_cmake_path "${TBB_SOURCE_DIR}/src/tbb/CMakeLists.txt")
file (READ "${tbb_cmake_path}" tbb_cmake)

set (original_path [[${CMAKE_SOURCE_DIR}/integration/pkg-config/tbb.pc.in]])
set (patched_path [[${CMAKE_CURRENT_SOURCE_DIR}/../../integration/pkg-config/tbb.pc.in]])

string (FIND "${tbb_cmake}" "${patched_path}" patched_position)
if (NOT patched_position EQUAL -1)
	return ()
endif ()

string (FIND "${tbb_cmake}" "${original_path}" original_position)
if (original_position EQUAL -1)
	message (FATAL_ERROR "Cannot find the expected oneTBB pkg-config path in ${tbb_cmake_path}")
endif ()

string (REPLACE "${original_path}" "${patched_path}" tbb_cmake "${tbb_cmake}")
file (WRITE "${tbb_cmake_path}" "${tbb_cmake}")
