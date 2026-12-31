cmake_minimum_required (VERSION 3.5)
project (TimeIt)

enable_testing()    # Enables CTest functionality in CMake

# CMake built-in routine to find most MPI packages
# Defines MPI_FOUND, MPI_INCLUDE_PATH, and MPI_LIBRARIES. These
# variables include MPI_<lang>_INCLUDE_PATH and MPI_<lang>_LIBRARIES
# for each language enabled in the project (C, CXX, Fortran).
# Note: No "REQUIRED" here; so will build TimeIt even if MPI is missing.
find_package(MPI)

# Code coverage options for gcc
add_compile_options(-fprofile-arcs -ftest-coverage)
add_link_options(-fprofile-arcs -ftest-coverage)

# Add TimeIt and MPITimeIt build targets with their source code files
add_executable(TimeIt TimeIt.c)
add_executable(MPITimeIt MPITimeIt.c)
add_executable(coverage_test coverage_test.c)


# Needs an include path to the mpi.h file and to the MPI library
target_include_directories(MPITimeIt PUBLIC ${MPI_INCLUDE_PATH})
target_link_libraries(MPITimeIt ${MPI_LIBRARIES})

# Get all files with the extension .ctest and adds those to the test list for CTest
file(GLOB TESTFILES RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" "*.ctest")
foreach(TESTFILE ${TESTFILES})
    add_test(NAME ${TESTFILE} WORKING_DIRECTORY ${CMAKE_BINARY_DIR} COMMAND sh ${CMAKE_CURRENT_SOURCE_DIR}/${TESTFILE})
endforeach()

# A custom command, distclean, removes created files from the build process
add_custom_target(distclean COMMAND rm -rf CMakeCache.txt CMakeFiles CTestTestfile.cmake Makefile Testing cmake_install.cmake)

# cmake_minimum_required(VERSION 3.5)
# project(TimeIt C)

# enable_testing()

# # --- MPI ---
# # Load MPI for C; required because MPITimeIt depends on it
# find_package(MPI REQUIRED C)

# add_executable(TimeIt    TimeIt.c)
# add_executable(MPITimeIt MPITimeIt.c)
# target_link_libraries(MPITimeIt PRIVATE MPI::MPI_C)

# # --- Make CTest use Slurm's srun for MPI tests by default ---
# # These are cache variables so you can override them at configure time if needed.
# # Example override: cmake -S . -B build -DMPIEXEC_EXECUTABLE=$(which mpirun)
# set(MPIEXEC_EXECUTABLE "srun" CACHE FILEPATH "MPI launcher")
# set(MPIEXEC_NUMPROC_FLAG "-n" CACHE STRING "Flag used by MPIEXEC to specify number of processes")
# # Common Slurm preflags you might add later (left empty by default):
# # set(MPIEXEC_PREFLAGS "--mpi=pmix" CACHE STRING "Flags before executable")
# set(MPIEXEC_PREFLAGS "" CACHE STRING "Flags before executable")
# set(MPIEXEC_POSTFLAGS "" CACHE STRING "Flags after executable")

# # Optional: show what CTest will use
# message(STATUS "MPIEXEC: ${MPIEXEC_EXECUTABLE} ${MPIEXEC_NUMPROC_FLAG} <N> ${MPIEXEC_PREFLAGS} ... ${MPIEXEC_POSTFLAGS}")

# # --- Example MPI test using srun via the MPIEXEC_* vars ---
# # Adjust PROCS as you like or duplicate for multiple sizes.
# set(PROCS 4)
# add_test(
#   NAME mpitimeit_${PROCS}
#   COMMAND
#     ${MPIEXEC_EXECUTABLE}
#     ${MPIEXEC_NUMPROC_FLAG} ${PROCS}
#     ${MPIEXEC_PREFLAGS}
#     $<TARGET_FILE:MPITimeIt>
#     ${MPIEXEC_POSTFLAGS}
# )
# set_tests_properties(mpitimeit_${PROCS} PROPERTIES
#   WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
# )

# # --- Your existing ".ctest" shell-script tests (kept as-is) ---
# file(GLOB TESTFILES RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" "*.ctest")
# foreach(TESTFILE ${TESTFILES})
#   add_test(
#     NAME ${TESTFILE}
#     WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
#     COMMAND sh ${CMAKE_CURRENT_SOURCE_DIR}/${TESTFILE}
#   )
# endforeach()

# # --- distclean target (unchanged) ---
# add_custom_target(distclean
#   COMMAND rm -rf CMakeCache.txt CMakeFiles CTestTestfile.cmake Makefile Testing cmake_install.cmake
# )
