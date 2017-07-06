cmake_minimum_required (VERSION 2.8.2)
project (pdn_tree_model)

###################################
# CXXFLAGS
###################################
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=gnu++0x")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -pg")

###################################
# model source code
###################################
#add_subdirectory (pdn_tree)

###################################
# Unit test
###################################
if (CMAKE_COMPILER_IS_GNUCC AND (CMAKE_CXX_COMPILER_VERSION VERSION_GREATER 4.7 OR CMAKE_CXX_COMPILER_VERSION VERSION_EQUAL 4.7))
    add_subdirectory (test)
else()
    message(STATUS "Your GXX version is lower than 4.7, skip google test")
endif()

###################################
# via generator
###################################
add_subdirectory (gen_via)

###################################
# PDN Reader/Writer
###################################
add_subdirectory (pdnrw)

###################################
# IR-drop reducer by PDN
###################################
add_subdirectory (ir_pdn_mod)

enable_testing()
add_test (NAME runUnitTests COMMAND test/runUnitTests)
