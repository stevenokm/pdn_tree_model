
#ifndef UTIL_HPP
#define UTIL_HPP

#include <iostream>
#include <string>
#include <list>
#include <vector>
#include <utility>

#include "pdn_tree.hpp"
#include "ir_map.hpp"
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

typedef pdn_tree<ir_map> PDN;
typedef pdn_model::metal<ir_map> PDN_METAL;
typedef map<int, float> map_1d;
typedef map<int, map_1d> map_2d;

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

void pdn_to_grid(PDN& pdn, list<int> second_index_list);

void mod_pdn_block_list(list<PDN>& pdns_list,
                        const map_2d& M1_gradient_map,
                        const map_2d& M7_gradient_map);
pair<bool, int> find_voltage_peak(const map_2d& M1_gradient_map,
                                  const int& llx,
                                  const int& lly,
                                  const int& urx,
                                  const int& ury);
void gen_m1_fix_pdn(PDN& m6, PDN& m7, const map_2d& M1_gradient_map);
// void gen_voltage_hotspot(list<rect>& hotspot_list, const map_2d& ir_map);
// void import_ir_map(map_2d& ir_map, istream& ir_map_file);
void import_ir_map(list<PDN>& pdns_list, istream& ir_map_file);
void import_ir_gradient_map(map_2d& ir_gradient, istream& ir_gradient_file);
void scale_m7_width(PDN& m7,
                    PDN& mrdl,
                    const list<int>& idx_list,
                    const map_2d& M7_gradient_map);

#endif
