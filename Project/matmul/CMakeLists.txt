cmake_minimum_required(VERSION 3.16)
project(OpenMPDemo CXX)



set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenMP)
if (OpenMP_CXX_FOUND)
  add_executable(matmul main.cpp)
  target_link_libraries(matmul PUBLIC OpenMP::OpenMP_CXX)
else()
  message(WARNING "OpenMP not found. Building without it.")
  add_executable(matmul main.cpp)
endif()
