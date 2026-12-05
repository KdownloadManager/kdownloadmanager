# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "CMakeFiles/kdownloadmanager_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/kdownloadmanager_autogen.dir/ParseCache.txt"
  "kdownloadmanager_autogen"
  "tests/CMakeFiles/tst_kdownloadmanager_autogen.dir/AutogenUsed.txt"
  "tests/CMakeFiles/tst_kdownloadmanager_autogen.dir/ParseCache.txt"
  "tests/tst_kdownloadmanager_autogen"
  )
endif()
