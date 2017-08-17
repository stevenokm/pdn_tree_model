
#ifndef UTIL_HPP
#define UTIL_HPP

#include <iostream>
#include <string>
#include <list>
#include <vector>
#include <utility>

#include "pdn_tree.hpp"
//#include "rect.hpp"

using std::string;
using std::ofstream;
using std::ifstream;
using std::ostream;
using std::istream;
using std::list;
using std::vector;
using std::pair;

using pdn_model::pdn_tree;
using pdn_model::orientation;

typedef pdn_tree<int> PDN;
typedef pdn_model::metal<int> PDN_METAL;

const int sample_x_stepping = 100;
const int sample_start_time = 150;  // ps
const int sample_end_time = 250;    // ps
const int m1_width = 60;            // nm
const int m6_width = 1000;          // nm
const int m6_spacing = 2000;        // nm
const int m7_width = 2000;          // nm
const float m7_max_scale_ratio = 2.0;
const float threshold_drop_ratio = 0.015;

// define layer structure
void pdn_init_conf(vector<string>& pdn_layers,
                   vector<orientation>& layers_orientation,
                   list<list<string> >& vias_lists);

void print_vias(int x,
                int y,
                int width,
                int height,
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

#endif
