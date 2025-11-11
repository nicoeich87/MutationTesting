cmake_minimum_required(VERSION 3.14)

# Set the project name
project(MutationTesting)
set(CMAKE_CXX_STANDARD 20)

if (NOT CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR NOT CMAKE_CXX_COMPILER_VERSION VERSION_EQUAL "18.1.3")
  message(FATAL_ERROR "This project requires Clang 18.1.3")
endif()

# Add the executable
add_subdirectory(src)

add_subdirectory(test)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.17.0
)

FetchContent_MakeAvailable(googletest)

include(CTest)
