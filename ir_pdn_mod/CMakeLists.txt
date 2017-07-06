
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
# IR drop reducer by PDN
###################################
# Add source cpp file
file (GLOB IR_PDN_MOD_SRCS *.cpp)
add_executable (ir_pdn_mod ${IR_PDN_MOD_SRCS})
# Link executable
target_link_libraries (ir_pdn_mod ${Boost_LIBRARIES})
