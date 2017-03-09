cmake_minimum_required (VERSION 2.8.2)
project (pdn_tree_model)

###################################
# model source code
###################################
add_subdirectory (pdn_tree)

###################################
# Unit test
###################################
add_subdirectory (test)

enable_testing()
add_test (NAME runUnitTests COMMAND test/runUnitTests)
