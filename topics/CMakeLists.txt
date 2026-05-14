# Topic dispatch — each topic that has a CMakeLists.txt is added.
# New topics can be added by dropping a folder here with its own
# CMakeLists.txt; rerun cmake.

file(GLOB topic_dirs RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/*")
foreach(d IN LISTS topic_dirs)
  if(IS_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/${d}"
     AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${d}/CMakeLists.txt")
    add_subdirectory("${d}")
  endif()
endforeach()
