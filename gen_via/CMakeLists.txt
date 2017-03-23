
###################################
# boost library
###################################
find_package ( Boost 1.40 COMPONENTS program_options REQUIRED )
include_directories ( ${Boost_INCLUDE_DIR} )

###################################
# model library
###################################
include_directories (${pdn_tree_model_SOURCE_DIR}/pdn_tree)

###################################
# via generator
###################################
# Add source cpp file
file (GLOB GEN_VIA_SRCS *.cpp)
add_executable (gen_via ${GEN_VIA_SRCS})
# Link executable
target_link_libraries (gen_via pdn_tree ${Boost_LIBRARIES})
