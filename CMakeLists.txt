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
add_library(pdn_tree pdn_tree.cpp metal.cpp)
add_executable (runUnitTests unit_test.cpp)
# Link test executable against gtest & gtest_main
target_link_libraries (runUnitTests gtest gtest_main pdn_tree)
add_test (runUnitTests runUnitTests)
