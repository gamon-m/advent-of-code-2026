cmake_minimum_required(VERSION 3.20)

if (MSVC)
  set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

project("advent-of-code" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)

# Switch the day by editing this variable
set(DAY "03")
set(TARGET "day${DAY}")

set(ROOT "${CMAKE_CURRENT_SOURCE_DIR}")

file(GLOB day_sources CONFIGURE_DEPENDS "${ROOT}/days/day${DAY}/*.cpp")
file(GLOB common_sources CONFIGURE_DEPENDS "${ROOT}/src/*.cpp")

add_executable(${TARGET} ${day_sources} ${common_sources})

set_target_properties(${TARGET} PROPERTIES RUNTIME_OUTPUT_DIRECTORY
                      "${CMAKE_BINARY_DIR}/bin")
target_include_directories(${TARGET} PRIVATE "${ROOT}/src")
target_compile_definitions(${TARGET} PRIVATE INPUTS_PATH="${ROOT}/inputs/")
