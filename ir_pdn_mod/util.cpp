
#include <iostream>
#include <string>
#include <sstream>
#include <list>
#include <vector>
#include <climits>

#include "pdn_tree.hpp"
#include "util.hpp"

using std::cout;
using std::cerr;
using std::endl;
using std::string;
using std::ofstream;
using std::ifstream;
using std::ostream;
using std::istream;
using std::stringstream;
using std::getline;
using std::list;
using std::vector;

using pdn_model::pdn_tree;
using pdn_model::orientation;

// define layer structure
void pdn_init_conf(vector<string>& pdn_layers,
                   vector<orientation>& layers_orientation,
                   list<list<string> >& vias_lists) {
  // init layer structure
  pdn_layers.push_back(string("M1"));
  pdn_layers.push_back(string("M6"));
  pdn_layers.push_back(string("M7"));
  pdn_layers.push_back(string("MRDL"));

  layers_orientation.push_back(pdn_model::horizontal);
  layers_orientation.push_back(pdn_model::vertical);
  layers_orientation.push_back(pdn_model::horizontal);
  layers_orientation.push_back(pdn_model::vertical);

  list<string> vias_list;
  vias_list.push_back(string("VIA1"));
  vias_list.push_back(string("VIA2"));
  vias_list.push_back(string("VIA3"));
  vias_list.push_back(string("VIA4"));
  vias_list.push_back(string("VIA5"));
  vias_lists.push_back(vias_list);
  vias_list.clear();
  vias_list.push_back(string("VIA6"));
  vias_lists.push_back(vias_list);
  vias_list.clear();
  vias_list.push_back(string("VIA7"));
  vias_list.push_back(string("VIA8"));
  vias_list.push_back(string("VIARDL"));
  vias_lists.push_back(vias_list);
  vias_list.clear();
}

void print_vias(int x,
                int y,
                list<string>& via_list,
                ostream& to_file,
                ostream& sample_spice_file) {
  to_file.precision(3);
  to_file << std::fixed;
  for (list<string>::iterator it = via_list.begin(); it != via_list.end();
       it++) {
    to_file << ".via " << (float)x / 1000 << " " << (float)y / 1000 << " "
            << *it << endl;
    // template Nv6_18327251699464
    stringstream via_name;
    via_name << *it << x << "_" << y;
    // template .MEAS TRAN voltage_avg_nf12/u2/clk_r_REG109470_S11 AVG
    // V(Nf12/u4/clk_r_REG107740_S9) FROM=150ps TO=250ps
    sample_spice_file << ".MEAS TRAN voltage_avg_" << via_name.str()
                      << " AVG V(" << via_name.str() << ") "
                      << "FROM=" << sample_start_time << "ps "
                      << "TO=" << sample_end_time << "ps" << endl;
  }
}

void print_stack_vias(int x,
                      int y,
                      list<string>& via_list,
                      ostream& to_file,
                      ostream& sample_spice_file) {
  for (list<string>::iterator it = via_list.begin(); it != via_list.end();
       it++) {
    to_file << ".via " << (float)x / 1000 << " " << (float)y / 1000 << " "
            << *it << endl;
  }
  // template Nv6_18327251699464
  stringstream via_name;
  via_name << "Nv1_" << x << "_" << y;
  // template .MEAS TRAN voltage_avg_nf12/u2/clk_r_REG109470_S11 AVG
  // V(Nf12/u4/clk_r_REG107740_S9) FROM=150ps TO=250ps
  sample_spice_file << ".MEAS TRAN voltage_avg_" << via_name.str() << " AVG V("
                    << via_name.str() << ") "
                    << "FROM=" << sample_start_time << "ps "
                    << "TO=" << sample_end_time << "ps" << endl;
}

void gen_row_block_via(istream& row_block_header_file,
                       PDN& last_layer_PDN,
                       list<string>& via_list,
                       ostream& row_block_output_file,
                       ostream& sample_spice_file,
                       PDN& pg_rail) {
  string line;
  int row_block_llx;
  int row_block_lly;
  int row_block_urx;
  int row_block_ury;
  int pg_pattern;
  int state = 0;

  while (getline(row_block_header_file, line)) {
    stringstream file_line(line);
    string token;
    float temp_float;

    file_line >> token;
    row_block_output_file << "# ";
    if (token == ".row_block") {
      file_line >> temp_float;
      row_block_llx = temp_float * 1000;
      file_line >> temp_float;
      row_block_lly = temp_float * 1000;
      file_line >> temp_float;
      row_block_urx = temp_float * 1000;
      file_line >> temp_float;
      row_block_ury = temp_float * 1000;
      row_block_output_file << "row block ((" << row_block_llx << " "
                            << row_block_lly << ") "
                            << "(" << row_block_urx << " " << row_block_ury
                            << "))";

      state = 1;
    } else if (token == ".pg_pattern") {
      file_line >> token;
      if (token == "PGP") {
        pg_pattern = 0;
      } else if (token == "GPG") {
        pg_pattern = 1;
      } else {
        pg_pattern = 2;
      }
      row_block_output_file << "pg pattern: " << pg_pattern;

      if (state == 1) {
        state = 2;
      } else {
        state = 0;
      }
    } else {
      row_block_output_file << token;
      state = 0;
    }

    file_line >> token;
    while (!file_line.eof()) {
      row_block_output_file << token;
      file_line >> token;
    }
    row_block_output_file << endl;

    row_block_output_file << line << endl;

    if (state == 2) {
      // TODO: the upper row's sample points are not output
      int row_block_mid_y = (row_block_lly + row_block_ury) / 2;
      int x_stepping = sample_x_stepping;
      int current_x = row_block_llx + x_stepping;
      list<string> sample_via(1, via_list.front());
      stringstream temp_ss;

      row_block_output_file.precision(3);
      row_block_output_file << std::fixed;
      for (PDN::iterator it = last_layer_PDN.begin();
           it != last_layer_PDN.end();
           it++) {
        if (it->point_start_x() > row_block_llx &&
            it->point_start_x() < row_block_urx) {
          // add sampling vias
          for (; current_x < it->point_start_x(); current_x += x_stepping) {
            print_stack_vias(current_x,
                             row_block_lly,
                             sample_via,
                             row_block_output_file,
                             sample_spice_file);
            print_stack_vias(current_x,
                             row_block_mid_y,
                             sample_via,
                             row_block_output_file,
                             sample_spice_file);
            print_stack_vias(current_x,
                             row_block_ury,
                             sample_via,
                             row_block_output_file,
                             temp_ss  // drop upper sample point
                             );
          }
          if (current_x == it->point_start_x()) {
            current_x += x_stepping;
          }
          // add follow pins via
          if (it->net_type() == "Power") {
            switch (pg_pattern) {
              case 0:
                print_stack_vias(it->point_start_x(),
                                 row_block_lly,
                                 via_list,
                                 row_block_output_file,
                                 sample_spice_file);
                print_stack_vias(it->point_start_x(),
                                 row_block_ury,
                                 via_list,
                                 row_block_output_file,
                                 temp_ss  // drop upper sample point
                                 );
                break;
              case 1:
                print_stack_vias(it->point_start_x(),
                                 row_block_mid_y,
                                 via_list,
                                 row_block_output_file,
                                 sample_spice_file);
                break;
              default:
                break;
            }
          } else if (it->net_type() == "Ground") {
            switch (pg_pattern) {
              case 0:
                print_stack_vias(it->point_start_x(),
                                 row_block_mid_y,
                                 via_list,
                                 row_block_output_file,
                                 sample_spice_file);
                break;
              case 1:
                print_stack_vias(it->point_start_x(),
                                 row_block_lly,
                                 via_list,
                                 row_block_output_file,
                                 sample_spice_file);
                print_stack_vias(it->point_start_x(),
                                 row_block_ury,
                                 via_list,
                                 row_block_output_file,
                                 temp_ss  // drop upper sample point
                                 );
                break;
              default:
                break;
            }
          } else {
          }
        }
      }
      // add sampling vias
      for (; current_x < row_block_urx; current_x += x_stepping) {
        print_stack_vias(current_x,
                         row_block_lly,
                         sample_via,
                         row_block_output_file,
                         sample_spice_file);
        print_stack_vias(current_x,
                         row_block_mid_y,
                         sample_via,
                         row_block_output_file,
                         sample_spice_file);
        print_stack_vias(current_x,
                         row_block_ury,
                         sample_via,
                         row_block_output_file,
                         temp_ss);  // drop upper sample point
      }

      // generate metal 1
      switch (pg_pattern) {
        case 0:
          pg_rail.insert(row_block_llx,
                         row_block_lly - m1_width / 2,
                         row_block_urx,
                         row_block_lly + m1_width / 2,
                         string("Power"));
          pg_rail.insert(row_block_llx,
                         row_block_mid_y - m1_width / 2,
                         row_block_urx,
                         row_block_mid_y + m1_width / 2,
                         string("Ground"));
          pg_rail.insert(row_block_llx,
                         row_block_ury - m1_width / 2,
                         row_block_urx,
                         row_block_ury + m1_width / 2,
                         string("Power"));
          break;
        case 1:
          pg_rail.insert(row_block_llx,
                         row_block_lly - m1_width / 2,
                         row_block_urx,
                         row_block_lly + m1_width / 2,
                         string("Ground"));
          pg_rail.insert(row_block_llx,
                         row_block_mid_y - m1_width / 2,
                         row_block_urx,
                         row_block_mid_y + m1_width / 2,
                         string("Power"));
          pg_rail.insert(row_block_llx,
                         row_block_ury - m1_width / 2,
                         row_block_urx,
                         row_block_ury + m1_width / 2,
                         string("Ground"));
          break;
        default:
          break;
      }
    }
  }
}

list<PDN> parse_pdn_block(istream& pdn_block_file,
                          vector<string>& pdn_layers,
                          vector<pdn_model::orientation>& layers_orientation,
                          ostream& pdn_block_output_file) {
  string line;
  int llx;
  int lly;
  int urx;
  int ury;
  int count = 0;

  list<PDN> pdn_list;
  for (int i = 0; i < pdn_layers.size(); i++) {
    pdn_list.push_back(PDN(i, layers_orientation[i]));
  }

  while (getline(pdn_block_file, line)) {
    stringstream file_line(line);
    string token;
    float temp_float;

    file_line >> token;
    pdn_block_output_file << "# ";
    if (token == ".pdn_block") {
      file_line >> temp_float;
      llx = temp_float * 1000;
      file_line >> temp_float;
      lly = temp_float * 1000;
      file_line >> temp_float;
      urx = temp_float * 1000;
      file_line >> temp_float;
      ury = temp_float * 1000;
      pdn_block_output_file << "PDN block ((" << llx << " " << lly << ") "
                            << "(" << urx << " " << ury << "))" << endl;
      pdn_block_output_file << line << endl;
      if (count > 0) {
        return pdn_list;
      } else {
        count++;
      }
    } else if (token == ".metal") {
      string temp_layer;
      string temp_net;
      file_line >> temp_float;
      llx = temp_float * 1000;
      file_line >> temp_float;
      lly = temp_float * 1000;
      file_line >> temp_float;
      urx = temp_float * 1000;
      file_line >> temp_float;
      ury = temp_float * 1000;
      file_line >> temp_layer;
      file_line >> temp_net;
      int aspect_ratio;
      if ((ury - lly) <= 0) {
        aspect_ratio = INT_MAX;
      } else {
        aspect_ratio = (urx - llx) / (ury - lly);
      }
      pdn_block_output_file << "RATIO: " << aspect_ratio << endl << "# ";
      for (list<PDN>::iterator it = pdn_list.begin(); it != pdn_list.end();
           it++) {
        if (pdn_layers[it->get_metal_layer()] == temp_layer) {
          PDN::iterator pdn_it = it->insert(llx, lly, urx, ury, temp_net);
          pdn_block_output_file << "INSERT "
                                << pdn_layers[it->get_metal_layer()] << " "
                                << *pdn_it << endl;
          break;
        }
      }
    } else if (token == ".bump") {
      pdn_block_output_file << token << endl << line << endl;
    } else {
      pdn_block_output_file << line << endl;
    }
  }
  return pdn_list;
}

void print_pdn_block_pdn_tree(PDN& pdn_layer,
                              const string& layer_name,
                              ostream& pdn_block_output_file) {
  PDN::iterator pdn_it;
  pdn_block_output_file.precision(3);
  pdn_block_output_file << std::fixed;
  for (pdn_it = pdn_layer.begin(); pdn_it != pdn_layer.end(); pdn_it++) {
    pdn_block_output_file << ".metal " << (float)pdn_it->start_x() / 1000 << " "
                          << (float)pdn_it->start_y() / 1000 << " "
                          << (float)pdn_it->end_x() / 1000 << " "
                          << (float)pdn_it->end_y() / 1000 << " " << layer_name
                          << " " << pdn_it->net_type() << endl;
    pdn_block_output_file << "# PAYLOAD " << pdn_it->get_payload() << endl;
  }
}

void gen_two_layer_via(PDN& PDN1,
                       PDN& PDN2,
                       list<string>& via_list,
                       ostream& pdn_block_output_stream,
                       ostream& sample_spice_file) {
  if (PDN1.get_horizontal_vertical() == PDN2.get_horizontal_vertical()) {
    return;
  }
  for (PDN::iterator it1 = PDN1.begin(); it1 != PDN1.end(); it1++) {

    int start_index_1;
    int end_index_1;
    if (PDN2.get_horizontal_vertical() == pdn_model::horizontal) {
      start_index_1 = it1->point_start_y();
      end_index_1 = it1->point_end_y();
    } else if (PDN2.get_horizontal_vertical() == pdn_model::vertical) {
      start_index_1 = it1->point_start_x();
      end_index_1 = it1->point_end_x();
    }

    for (PDN::iterator it2 = PDN2.lower_bound(start_index_1);
         it2 != PDN2.upper_bound(end_index_1) && it2 != PDN2.end();
         it2++) {
      if (it1->net_type() == it2->net_type()) {
        if (PDN1.get_horizontal_vertical() == pdn_model::vertical) {
          print_vias(it1->point_start_x(),
                     it2->point_start_y(),
                     via_list,
                     pdn_block_output_stream,
                     sample_spice_file);
        } else if (PDN1.get_horizontal_vertical() == pdn_model::horizontal) {
          print_vias(it2->point_start_x(),
                     it1->point_start_y(),
                     via_list,
                     pdn_block_output_stream,
                     sample_spice_file);
        }
      }
    }
  }
}

void mod_pdn_block_list(list<PDN>& pdns_list) {}
void pdn_to_grid(PDN& pdn, list<int> second_index_list) {
  for (list<int>::iterator idx_it = second_index_list.begin();
       idx_it != second_index_list.end();
       idx_it++) {
    // cout << *idx_it << " ";
    for (PDN::iterator metal_it = pdn.begin(); metal_it != pdn.end();) {
      PDN::iterator result_it = pdn.split(metal_it, *idx_it).second;
      if (result_it == pdn.end()) {
        metal_it++;
      } else {
        metal_it = result_it;
      }
    }
  }
  // cout << endl;
}

void import_ir_map(list<PDN>& pdns_list, istream& ir_map_file) {
  string line;
  int x;
  int y;
  double value;

  while (getline(ir_map_file, line)) {
    stringstream file_line(line);
    ir_map::ir_map_element temp;
    file_line >> temp;

    list<PDN>::iterator pdn_it = pdns_list.begin();
    for (pdn_it++; pdn_it != pdns_list.end(); pdn_it++) {
      int first_idx = (pdn_it->get_horizontal_vertical() == pdn_model::vertical)
                          ? temp.x
                          : temp.y;
      int second_idx =
          (pdn_it->get_horizontal_vertical() == pdn_model::vertical) ? temp.y
                                                                     : temp.x;
      PDN::first_index_tree_it first_upper_bound =
          pdn_it->upper_bound_tree(first_idx);
      first_upper_bound++;
      for (PDN::first_index_tree_it first_it =
               pdn_it->lower_bound_tree(first_idx);
           first_it != first_upper_bound &&
               first_it != pdn_it->first_tree_end();
           first_it++) {
        PDN::second_index_tree_it second_upper_bound =
            first_it->second.upper_bound(second_idx);
        second_upper_bound++;
        for (PDN::second_index_tree_it second_it =
                 first_it->second.lower_bound(second_idx);
             second_it != second_upper_bound &&
                 second_it != first_it->second.end();
             second_it++) {
          // if(abs(second_it->second.get_payload()) > abs(value)) {
          // second_it->second.get_payload().ir_map_list.push_back(ir_map::ir_map_element(x,
          // y, value));
          second_it->second.get_payload().ir_map_list.push_back(temp);
          //}
        }
      }
    }
  }
}
