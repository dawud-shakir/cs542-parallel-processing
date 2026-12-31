cmake_minimum_required(VERSION 3.16)
project(OpenMPDemo CXX)

# put near the top, after project()
if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  string(REPLACE "-stdlib=libc++" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenMP)
if (OpenMP_CXX_FOUND)
  add_executable(omp_demo main.cpp)
  target_link_libraries(omp_demo PUBLIC OpenMP::OpenMP_CXX)
else()
  message(WARNING "OpenMP not found. Building without it.")
  add_executable(omp_demo main.cpp)
endif()
