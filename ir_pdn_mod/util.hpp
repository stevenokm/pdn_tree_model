
#ifndef UTIL_HPP
#define UTIL_HPP

#include <iostream>
#include <string>
#include <list>
#include <vector>

#include "pdn_tree.hpp"
#include "ir_map.hpp"

using std::string;
using std::ofstream;
using std::ifstream;
using std::ostream;
using std::istream;
using std::list;
using std::vector;

using pdn_model::pdn_tree;
using pdn_model::orientation;

typedef pdn_tree< ir_map > PDN;

const int sample_x_stepping = 100;
const int sample_start_time = 150;  // ps
const int sample_end_time = 250;    // ps
const int m1_width = 60;            // nm

// define layer structure
void pdn_init_conf(vector<string>& pdn_layers,
                   vector<orientation>& layers_orientation,
                   list<list<string> >& vias_lists);

void print_vias(int x,
                int y,
                list<string>& via_list,
                ostream& to_file,
                ostream& sample_spice_file);

void print_stack_vias(int x,
                      int y,
                      list<string>& via_list,
                      ostream& to_file,
                      ostream& sample_spice_file);

void gen_row_block_via(istream& row_block_header_file,
                       PDN& last_layer_PDN,
                       list<string>& via_list,
                       ostream& row_block_output_file,
                       ostream& sample_spice_file,
                       PDN& pg_rail);

list<PDN> parse_pdn_block(istream& pdn_block_file,
                          vector<string>& pdn_layers,
                          vector<pdn_model::orientation>& layers_orientation,
                          ostream& pdn_block_output_file);

void print_pdn_block_pdn_tree(PDN& pdn_layer,
                              const string& layer_name,
                              ostream& pdn_block_output_file);

void gen_two_layer_via(PDN& PDN1,
                       PDN& PDN2,
                       list<string>& via_list,
                       ostream& pdn_block_output_stream,
                       ostream& sample_spice_file);

void mod_pdn_block_list(list<PDN>& pdns_list);
void pdn_to_grid(PDN& pdn, list<int> second_index_list);
void import_ir_map(list<PDN>& pdn, istream& ir_map_file);

#endif
