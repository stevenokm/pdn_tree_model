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

###################################
# via generator
###################################
add_subdirectory (gen_via)

###################################
# PDN Reader/Writer
###################################
add_subdirectory (pdnrw)

enable_testing()
add_test (NAME runUnitTests COMMAND test/runUnitTests)
