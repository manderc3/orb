cmake_minimum_required(VERSION 3.5)

project(orb-engine)

option(USE_DEBUG "Enter debug mode" OFF)
if (USE_DEBUG)
  add_definitions(-DDEBUG)
endif()

set(CMAKE_BUILD_TYPE Debug)
set(LANGUAGE CXX)
set(CMAKE_CXX_STANDARD 23)

include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.16.1
)
FetchContent_MakeAvailable(Catch2)

file(GLOB SOURCES ${CMAKE_SOURCE_DIR}/container/test/test_matrix.cpp)

add_executable(container-tests ${SOURCES})
target_include_directories(container-tests PRIVATE ${CMAKE_SOURCE_DIR}/container/include)
target_link_libraries(container-tests PRIVATE Catch2::Catch2WithMain)