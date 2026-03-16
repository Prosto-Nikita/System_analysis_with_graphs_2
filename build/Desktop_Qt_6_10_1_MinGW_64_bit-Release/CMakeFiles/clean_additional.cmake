# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles\\System_analysis_with_graphs_2_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\System_analysis_with_graphs_2_autogen.dir\\ParseCache.txt"
  "System_analysis_with_graphs_2_autogen"
  )
endif()
