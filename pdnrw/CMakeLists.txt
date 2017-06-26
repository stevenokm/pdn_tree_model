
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
file (GLOB PDNRW_SRCS *.cpp)
add_executable (pdnrw ${PDNRW_SRCS})
# Link executable
target_link_libraries (pdnrw pdn_tree ${Boost_LIBRARIES})
