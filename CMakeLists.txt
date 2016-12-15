cmake_minimum_required (VERSION 2.6)
project (pdn_tree_model)

###################################
# google test
###################################
add_subdirectory (googletest)
enable_testing()
include_directories (${gtest_SOURCE_DIR}/include ${gtest_SOURCE_DIR})

###################################
# Unit test
###################################
# Add test cpp file
add_executable (runUnitTests unit_test.cpp)
# Link test executable against gtest & gtest_main
target_link_libraries (runUnitTests gtest gtest_main)
add_test (runUnitTests runUnitTests)
