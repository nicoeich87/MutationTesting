SET(HEADER_PATH ${CMAKE_SOURCE_DIR}/inc)

set(HEADERS ${HEADER_PATH})

set(SOURCES ${CMAKE_SOURCE_DIR}/src/main.cpp)

add_executable(main ${SOURCES} ${HEADERS})

target_include_directories(main PRIVATE ${HEADER_PATH})
set_target_properties(main PROPERTIES LINKER_LANGUAGE CXX)
