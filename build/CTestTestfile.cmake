# CMake generated Testfile for 
# Source directory: D:/ITMO/ALGORITHM/QuickSort_final
# Build directory: D:/ITMO/ALGORITHM/QuickSort_final/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
include("D:/ITMO/ALGORITHM/QuickSort_final/build/SortTest_e3b0c442_include.cmake")
if(CTEST_CONFIGURATION_TYPE MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
  add_test(StandaloneCheck "D:/ITMO/ALGORITHM/QuickSort_final/build/Debug/StandaloneCheck.exe")
  set_tests_properties(StandaloneCheck PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "D:/ITMO/ALGORITHM/QuickSort_final/build/Debug/StandaloneCheck.exe" _BACKTRACE_TRIPLES "D:/ITMO/ALGORITHM/QuickSort_final/CMakeLists.txt;9;add_test;D:/ITMO/ALGORITHM/QuickSort_final/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
  add_test(StandaloneCheck "D:/ITMO/ALGORITHM/QuickSort_final/build/Release/StandaloneCheck.exe")
  set_tests_properties(StandaloneCheck PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "D:/ITMO/ALGORITHM/QuickSort_final/build/Release/StandaloneCheck.exe" _BACKTRACE_TRIPLES "D:/ITMO/ALGORITHM/QuickSort_final/CMakeLists.txt;9;add_test;D:/ITMO/ALGORITHM/QuickSort_final/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
  add_test(StandaloneCheck "D:/ITMO/ALGORITHM/QuickSort_final/build/MinSizeRel/StandaloneCheck.exe")
  set_tests_properties(StandaloneCheck PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "D:/ITMO/ALGORITHM/QuickSort_final/build/MinSizeRel/StandaloneCheck.exe" _BACKTRACE_TRIPLES "D:/ITMO/ALGORITHM/QuickSort_final/CMakeLists.txt;9;add_test;D:/ITMO/ALGORITHM/QuickSort_final/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
  add_test(StandaloneCheck "D:/ITMO/ALGORITHM/QuickSort_final/build/RelWithDebInfo/StandaloneCheck.exe")
  set_tests_properties(StandaloneCheck PROPERTIES  _CMAKE_TEST_BUILD_DEPENDS "D:/ITMO/ALGORITHM/QuickSort_final/build/RelWithDebInfo/StandaloneCheck.exe" _BACKTRACE_TRIPLES "D:/ITMO/ALGORITHM/QuickSort_final/CMakeLists.txt;9;add_test;D:/ITMO/ALGORITHM/QuickSort_final/CMakeLists.txt;0;")
else()
  add_test(StandaloneCheck NOT_AVAILABLE)
endif()
subdirs("_deps/googletest-build")
