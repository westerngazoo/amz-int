# toolkit — hand-rolled C primitives that replace what STL would give us
# in C++. Built up topic-by-topic. Empty until we start Topic #2 (Data
# structures); for now exercises just link an INTERFACE library that
# contributes the include path.

file(GLOB TOOLKIT_SRC CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")

if(TOOLKIT_SRC)
  add_library(toolkit STATIC ${TOOLKIT_SRC})
  target_include_directories(toolkit PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
else()
  add_library(toolkit INTERFACE)
  target_include_directories(toolkit INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
endif()

# Toolkit unit tests — added as we build each primitive.
file(GLOB TOOLKIT_TESTS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_*.c")
foreach(test_src IN LISTS TOOLKIT_TESTS)
  get_filename_component(test_name "${test_src}" NAME_WE)
  add_executable("${test_name}" "${test_src}")
  target_link_libraries("${test_name}" PRIVATE toolkit)
  add_test(NAME "toolkit/${test_name}" COMMAND "${test_name}")
  set_tests_properties("toolkit/${test_name}" PROPERTIES LABELS "toolkit")
endforeach()
