# AmazonPrep.cmake — helpers used by every topic.
#
# add_exercise(<name>)
#   Registers an exercise in the current topic. The current topic name is
#   inferred from the directory name of the calling CMakeLists.txt, so a
#   call from topics/01-programming-language/CMakeLists.txt produces a
#   target named  01_programming_language_<name>  and a CTest entry
#   01-programming-language/<name>.
#
#   Looks in exercises/<name>/ for:
#     solution.c    — the typed-up version of what was implemented on paper
#     test.c        — driver / assertions (optional but recommended)
#     solution.cpp  — optional C++ counterpart (for language-comparison
#                     exercises). Built as a SEPARATE target with suffix
#                     _cpp and a CTest entry  <topic>/<name>_cpp.
#     test.cpp      — driver / assertions for the C++ counterpart
#     reference.c   — built as a SEPARATE target with suffix _ref so the
#                     user's solution is exercised by default and the
#                     reference is only built when explicitly invoked
#
#   The exercise's own directory is added to the include path so headers
#   can sit next to the sources without prefix gymnastics.

function(add_exercise name)
  get_filename_component(topic_dir "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
  string(REPLACE "-" "_" topic_slug "${topic_dir}")
  string(REPLACE "-" "_" name_slug "${name}")
  set(target "${topic_slug}_${name_slug}")
  set(test_name "${topic_dir}/${name}")
  set(ex_dir "${CMAKE_CURRENT_SOURCE_DIR}/exercises/${name}")

  if(NOT IS_DIRECTORY "${ex_dir}")
    message(WARNING "add_exercise(${name}): directory not found at ${ex_dir}")
    return()
  endif()

  set(sources)
  foreach(src solution.c test.c)
    if(EXISTS "${ex_dir}/${src}")
      list(APPEND sources "${ex_dir}/${src}")
    endif()
  endforeach()

  if(NOT sources)
    message(STATUS "add_exercise(${name}): no solution.c/test.c yet — skipping")
  else()
    add_executable("${target}" ${sources})
    target_include_directories("${target}" PRIVATE "${ex_dir}")
    if(TARGET toolkit)
      target_link_libraries("${target}" PRIVATE toolkit)
    endif()
    add_test(NAME "${test_name}" COMMAND "${target}")
    set_tests_properties("${test_name}" PROPERTIES LABELS "${topic_dir}")

    # Convenience targets so you don't have to type the long full name:
    #   cmake --build build --target <name>       -> just compile this one
    #   cmake --build build --target run-<name>   -> compile AND run its test
    # (<name> here is the exercise dir name, e.g. 02-tagged-union-node)
    if(NOT TARGET "${name}")
      add_custom_target("${name}" DEPENDS "${target}")
    endif()
    if(NOT TARGET "run-${name}")
      add_custom_target("run-${name}"
        COMMAND "${CMAKE_CTEST_COMMAND}"
                --output-on-failure -R "^${test_name}$"
        DEPENDS "${target}"
        WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
        VERBATIM
        USES_TERMINAL)
    endif()
  endif()

  # ---- C++ counterpart (optional, only built if solution.cpp / test.cpp exist) ----
  set(cpp_sources)
  foreach(src solution.cpp test.cpp)
    if(EXISTS "${ex_dir}/${src}")
      list(APPEND cpp_sources "${ex_dir}/${src}")
    endif()
  endforeach()

  if(cpp_sources)
    set(cpp_target "${target}_cpp")
    set(cpp_test_name "${test_name}_cpp")
    add_executable("${cpp_target}" ${cpp_sources})
    target_include_directories("${cpp_target}" PRIVATE "${ex_dir}")
    add_test(NAME "${cpp_test_name}" COMMAND "${cpp_target}")
    set_tests_properties("${cpp_test_name}" PROPERTIES LABELS "${topic_dir}")

    if(NOT TARGET "${name}_cpp")
      add_custom_target("${name}_cpp" DEPENDS "${cpp_target}")
    endif()
    if(NOT TARGET "run-${name}_cpp")
      add_custom_target("run-${name}_cpp"
        COMMAND "${CMAKE_CTEST_COMMAND}"
                --output-on-failure -R "^${cpp_test_name}$"
        DEPENDS "${cpp_target}"
        WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
        VERBATIM
        USES_TERMINAL)
    endif()
  endif()

  if(EXISTS "${ex_dir}/reference.c")
    set(ref_target "${target}_ref")
    set(ref_sources "${ex_dir}/reference.c")
    if(EXISTS "${ex_dir}/test.c")
      list(APPEND ref_sources "${ex_dir}/test.c")
    endif()
    add_executable("${ref_target}" EXCLUDE_FROM_ALL ${ref_sources})
    target_include_directories("${ref_target}" PRIVATE "${ex_dir}")
    if(TARGET toolkit)
      target_link_libraries("${ref_target}" PRIVATE toolkit)
    endif()
  endif()
endfunction()


# add_topic_exercises()
#   Discovers every subdirectory of exercises/ that contains a solution.c
#   or test.c and calls add_exercise on it. Saves listing every exercise
#   by hand. Re-run cmake after creating a new exercise directory.

function(add_topic_exercises)
  set(ex_root "${CMAKE_CURRENT_SOURCE_DIR}/exercises")
  if(NOT IS_DIRECTORY "${ex_root}")
    return()
  endif()
  # CONFIGURE_DEPENDS makes the build system re-glob at build time, so
  # adding a new exercises/<name>/ directory triggers a reconfigure on
  # the next `cmake --build` — no manual re-run of `cmake -S . -B build`.
  file(GLOB children
    RELATIVE "${ex_root}"
    CONFIGURE_DEPENDS
    "${ex_root}/*")
  foreach(child IN LISTS children)
    if(IS_DIRECTORY "${ex_root}/${child}")
      if(EXISTS "${ex_root}/${child}/solution.c"
         OR EXISTS "${ex_root}/${child}/test.c"
         OR EXISTS "${ex_root}/${child}/solution.cpp"
         OR EXISTS "${ex_root}/${child}/test.cpp")
        add_exercise("${child}")
      endif()
    endif()
  endforeach()
endfunction()
