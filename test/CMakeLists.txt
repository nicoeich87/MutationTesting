enable_testing()

add_executable(
  mainTest
  mainTest.cpp
)

target_include_directories(
  mainTest
  PRIVATE
  ${CMAKE_SOURCE_DIR}/inc
)

target_link_libraries(
  mainTest
  gtest_main
)

target_compile_options(
  mainTest
  PRIVATE

  -O0

  # Specify the path to the Mull IR frontend plugin for mutation testing
  -fpass-plugin=/usr/lib/mull-ir-frontend-18

  # This line adds the compiler flag `-g`, which includes debug information in the compiled binaries.
  -g

  # This line adds the compiler flag `-grecord-command-line`, which instructs
  # the compiler to record the command-line arguments used during compilation
  # in the debug information. This can be useful for debugging or reproducing
  # the build environment.
  -grecord-command-line

  # -fprofile-instr-generate: This compiler flag enables the generation of profiling instrumentation
  # for code coverage analysis. It is used to collect execution counts for each part of the program
  # during runtime, which can later be used to generate coverage reports.
  -fprofile-instr-generate

  # -fcoverage-mapping: This compiler flag works in conjunction with -fprofile-instr-generate.
  # It generates the mapping information required to associate the collected profiling data
  # with the source code, enabling the creation of human-readable coverage reports.

  -fcoverage-mapping

)

target_link_options(
  mainTest
  PRIVATE
  -fprofile-instr-generate
)

include(GoogleTest)
gtest_discover_tests(mainTest)
