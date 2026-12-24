# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles\\SpotifyTrackSearchGUI_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\SpotifyTrackSearchGUI_autogen.dir\\ParseCache.txt"
  "SpotifyTrackSearchGUI_autogen"
  )
endif()
