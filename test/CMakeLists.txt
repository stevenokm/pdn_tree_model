###################################
# google test
###################################
add_subdirectory (googletest)

include_directories (${gtest_SOURCE_DIR}/include ${gtest_SOURCE_DIR} ${pdn_tree_model_SOURCE_DIR}/pdn_tree)
###################################
# Unit test
###################################
# Add test cpp file
add_executable (runUnitTests unit_test.cpp)
# Link test executable against gtest & gtest_main
target_link_libraries (runUnitTests gtest gtest_main pdn_tree)
