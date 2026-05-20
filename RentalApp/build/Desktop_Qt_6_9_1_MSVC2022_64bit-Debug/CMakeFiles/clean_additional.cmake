# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\RentalApp_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\RentalApp_autogen.dir\\ParseCache.txt"
  "RentalApp_autogen"
  )
endif()
