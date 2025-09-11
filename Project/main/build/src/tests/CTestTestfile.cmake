# CMake generated Testfile for 
# Source directory: /Users/macintosh/UNM/CS542/Project/main/src/tests
# Build directory: /Users/macintosh/UNM/CS542/Project/main/build/src/tests
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(test_finalize_Test "mpirun" "-n" "4" "./test_finalize")
set_tests_properties(test_finalize_Test PROPERTIES  _BACKTRACE_TRIPLES "/Users/macintosh/UNM/CS542/Project/main/src/tests/CMakeLists.txt;17;add_test;/Users/macintosh/UNM/CS542/Project/main/src/tests/CMakeLists.txt;0;")
add_test(test_init_Test "mpirun" "-n" "4" "./test_init")
set_tests_properties(test_init_Test PROPERTIES  _BACKTRACE_TRIPLES "/Users/macintosh/UNM/CS542/Project/main/src/tests/CMakeLists.txt;17;add_test;/Users/macintosh/UNM/CS542/Project/main/src/tests/CMakeLists.txt;0;")
add_test(test_print_Test "mpirun" "-n" "4" "./test_print")
set_tests_properties(test_print_Test PROPERTIES  _BACKTRACE_TRIPLES "/Users/macintosh/UNM/CS542/Project/main/src/tests/CMakeLists.txt;17;add_test;/Users/macintosh/UNM/CS542/Project/main/src/tests/CMakeLists.txt;0;")
