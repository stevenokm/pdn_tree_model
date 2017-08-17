
#include <iostream>
#include <string>
#include <sstream>
#include <list>
#include <vector>
#include <climits>
#include <algorithm>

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
using std::max;
using std::min;
using std::make_pair;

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
                int width,
                int height,
                list<string>& via_list,
                ostream& to_file,
                ostream& sample_spice_file) {
  to_file.precision(3);
  to_file << std::fixed;
  for (list<string>::iterator it = via_list.begin(); it != via_list.end();
       it++) {
    to_file << ".via " << (float)x / 1000 << " " << (float)y / 1000 << " "
            << *it << " " << (float)width / 1000 << " " << (float)height / 1000
            << endl;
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

    PDN::iterator PDN2_lower_bound = PDN2.lower_bound(start_index_1);
    PDN::iterator PDN2_upper_bound = PDN2.upper_bound(end_index_1);
    for (PDN::iterator it2 = PDN2_lower_bound;
         it2 != PDN2_upper_bound && it2 != PDN2.end();
         it2++) {
      if (it1->net_type() == it2->net_type()) {
        if (PDN1.get_horizontal_vertical() == pdn_model::vertical) {
          print_vias(it1->point_start_x(),
                     it2->point_start_y(),
                     it1->point_width(),
                     it2->point_width(),
                     via_list,
                     pdn_block_output_stream,
                     sample_spice_file);
        } else if (PDN1.get_horizontal_vertical() == pdn_model::horizontal) {
          print_vias(it2->point_start_x(),
                     it1->point_start_y(),
                     it2->point_width(),
                     it1->point_width(),
                     via_list,
                     pdn_block_output_stream,
                     sample_spice_file);
        }
      }
    }
  }
}

void pdn_to_grid(PDN& pdn, list<int> second_index_list) {
  for (list<int>::iterator idx_it = second_index_list.begin();
       idx_it != second_index_list.end();
       idx_it++) {
    cout << "SPLIT: " << *idx_it << endl;
    for (PDN::iterator metal_it = pdn.begin(); metal_it != pdn.end();
         metal_it++) {
      pair<PDN::iterator, PDN::iterator> result_it =
          pdn.split(metal_it, *idx_it);
      if (result_it.second != pdn.end()) {
        metal_it = result_it.second;
        cout << "ORIG " << *result_it.first << endl;
        cout << "INSERT " << *result_it.second << endl;
      }
    }
  }
  cout << endl;
}

void mod_pdn_block_list(list<PDN>& pdns_list,
                        const map_2d& M1_gradient_map,
                        const map_2d& M7_gradient_map) {

  list<PDN>::iterator pdn_m6_it = pdns_list.begin();
  pdn_m6_it++;
  list<int> idx_list;
  for (PDN::first_index_tree_it idx_it = pdn_m6_it->first_tree_begin();
       idx_it != pdn_m6_it->first_tree_end();
       idx_it++) {
    idx_list.push_back(idx_it->first);
  }

  list<PDN>::iterator pdn_mrdl_it = pdns_list.end();
  pdn_mrdl_it--;
  list<PDN>::iterator pdn_m7_it = pdn_mrdl_it;
  pdn_m7_it--;

  gen_m1_fix_pdn(*pdn_m6_it, *pdn_m7_it, M1_gradient_map);
  scale_m7_width(*pdn_m7_it, *pdn_mrdl_it, idx_list, M7_gradient_map);
}

pair<bool, int> find_voltage_peak(const map_2d& M1_gradient_map,
                                  const int& llx,
                                  const int& lly,
                                  const int& urx,
                                  const int& ury) {
  int sum_x = 0;
  int peak_count = 0;
  map_2d::const_iterator y_upper_bound_it = M1_gradient_map.upper_bound(ury);
  for (map_2d::const_iterator y_it = M1_gradient_map.lower_bound(lly);
       y_it != y_upper_bound_it && y_it != M1_gradient_map.end();
       y_it++) {
    map_1d::const_iterator x_upper_bound_it = y_it->second.upper_bound(urx);
    map_1d::const_iterator pre_x_it;
    for (map_1d::const_iterator x_it = y_it->second.lower_bound(llx);
         x_it != x_upper_bound_it && x_it != y_it->second.end();) {
      pre_x_it = x_it;
      x_it++;
      if (x_it == y_it->second.end()) {
        break;
      }
      if ((pre_x_it->second * x_it->second) < 0 &&
          pre_x_it->second > x_it->second) {
        double dx_dv =
            (x_it->first - pre_x_it->first) / (x_it->second - pre_x_it->second);
        int zero_point_x =
            pre_x_it->first + int((0 - pre_x_it->second) * dx_dv);
        cout << "peak: " << pre_x_it->first << " " << y_it->first << " "
             << pre_x_it->second << " -> " << zero_point_x << " " << y_it->first
             << " "
             << " 0 -> " << x_it->first << " " << y_it->first << " "
             << x_it->second << endl;
        sum_x += zero_point_x;
        peak_count++;
      }
    }
  }
  if (peak_count > 0) {
    return make_pair(true, int(sum_x / peak_count));
  }
  return make_pair(false, 0);
}

void gen_m1_fix_pdn(PDN& m6, PDN& m7, const map_2d& M1_gradient_map) {
  list<PDN_METAL> insert_metal_list;
  if (m7.get_horizontal_vertical() == m6.get_horizontal_vertical()) {
    return;
  }
  PDN::first_index_tree_it pre_it1;
  for (PDN::first_index_tree_it it1 = m7.first_tree_begin();
       it1 != m7.first_tree_end();) {
    pre_it1 = it1;
    it1++;
    if (it1 == m7.first_tree_end()) {
      break;
    }

    // find M7 PG neighbor
    // PDN::first_index_tree_it vdd1_it = pre_it1;
    // PDN::first_index_tree_it vdd2_it = it1;
    // PDN::first_index_tree_it gnd1_it = pre_it1;
    // PDN::first_index_tree_it gnd2_it = it1;
    // for (; vdd1_it != m7.first_tree_begin() &&
    // vdd1_it->second.begin()->second.net_type() != "Power"; vdd1_it--);
    // for (; vdd2_it != m7.first_tree_end() &&
    // vdd2_it->second.begin()->second.net_type() != "Power"; vdd2_it++);
    // if (vdd2_it == m7.first_tree_end()) { vdd2_it--; }
    // for (; gnd1_it != m7.first_tree_begin() &&
    // gnd1_it->second.begin()->second.net_type() != "Ground"; gnd1_it--);
    // for (; gnd2_it != m7.first_tree_end() &&
    // gnd2_it->second.begin()->second.net_type() != "Ground"; gnd2_it++);
    // if (gnd2_it == m7.first_tree_end()) { gnd2_it--; }

    int start_index_1 = min(it1->second.begin()->second.point_start_x(),
                            pre_it1->second.begin()->second.point_start_x());
    PDN::second_index_tree_it pre_it1_back_it = pre_it1->second.end();
    pre_it1_back_it--;
    PDN::second_index_tree_it it1_back_it = it1->second.end();
    it1_back_it--;
    int end_index_1 = max(it1_back_it->second.point_end_x(),
                          pre_it1_back_it->second.point_end_x());
    PDN::first_index_tree_it m6_lower_bound =
        m6.lower_bound_tree(start_index_1);
    PDN::first_index_tree_it m6_upper_bound = m6.upper_bound_tree(end_index_1);
    if (start_index_1 + m6_width * 3 + m6_spacing * 3 < m6_lower_bound->first) {
      // map_2d::const_iterator y_upper_bound_it =
      // M1_gradient_map.upper_bound(it1->first);
      // for (map_2d::const_iterator y_it =
      // M1_gradient_map.lower_bound(pre_it1->first);
      //    y_it != y_upper_bound_it && y_it != M1_gradient_map.end();
      //    y_it++) {
      //  map_1d::const_iterator x_upper_bound_it =
      // y_it->second.upper_bound(m6_lower_bound->first);
      //  map_1d::const_iterator pre_x_it;
      //  for (map_1d::const_iterator x_it =
      // y_it->second.lower_bound(start_index_1);
      //      x_it != x_upper_bound_it && x_it != y_it->second.end();) {
      //      pre_x_it = x_it;
      //      x_it++;
      //      if (x_it == y_it->second.end()) {
      //        break;
      //      }
      //      if ((pre_x_it->second * x_it->second) < 0
      //          && pre_x_it->second > x_it->second) {
      //        cout << "peak: " << pre_x_it->first << " "
      //          << y_it->first << " "
      //          << pre_x_it->second << " -> "
      //          << x_it->first << " "
      //          << y_it->first << " "
      //          << x_it->second
      //          << endl;
      //      }
      //  }
      //}
      pair<bool, int> res = find_voltage_peak(M1_gradient_map,
                                              start_index_1,
                                              pre_it1->first,
                                              m6_lower_bound->first,
                                              it1->first);
      if (res.first) {
        // PDN::second_index_tree_it vdd1_lower_bound =
        // vdd1_it->second.lower_bound(res.second);
        // PDN::second_index_tree_it vdd1_upper_bound =
        // vdd1_it->second.upper_bound(res.second);
        // PDN::second_index_tree_it vdd2_lower_bound =
        // vdd2_it->second.lower_bound(res.second);
        // PDN::second_index_tree_it vdd2_upper_bound =
        // vdd2_it->second.upper_bound(res.second);
        // if (vdd1_lower_bound == vdd1_upper_bound
        //  && vdd1_lower_bound != vdd1_it->second.begin()) {
        //  vdd1_lower_bound--;
        //}
        // if (vdd2_lower_bound == vdd2_upper_bound
        //  && vdd2_lower_bound != vdd2_it->second.begin()) {
        //  vdd2_lower_bound--;
        //}
        // if ((res.second <= vdd1_lower_bound->second.point_end_x() &&
        //      vdd1_lower_bound->second.get_payload().need_fix) ||
        //  (res.second <= vdd2_lower_bound->second.point_end_x() &&
        //      vdd2_lower_bound->second.get_payload().need_fix)) {
        //  insert_metal_list.push_back(metal(
        //}
        // PDN::second_index_tree_it gnd1_lower_bound =
        // gnd1_it->second.lower_bound(res.second);
        // PDN::second_index_tree_it gnd1_upper_bound =
        // gnd1_it->second.upper_bound(res.second);
        // PDN::second_index_tree_it gnd2_lower_bound =
        // gnd2_it->second.lower_bound(res.second);
        // PDN::second_index_tree_it gnd2_upper_bound =
        // gnd2_it->second.upper_bound(res.second);
        // if (gnd1_lower_bound == gnd1_upper_bound
        //  && gnd1_lower_bound != gnd1_it->second.begin()) {
        //  gnd1_lower_bound--;
        //}
        // if (gnd2_lower_bound == gnd2_upper_bound
        //  && gnd2_lower_bound != gnd2_it->second.begin()) {
        //  gnd2_lower_bound--;
        //}
        PDN::second_index_tree_it pre_it1_lower_bound =
            pre_it1->second.lower_bound(res.second);
        PDN::second_index_tree_it pre_it1_upper_bound =
            pre_it1->second.upper_bound(res.second);
        PDN::second_index_tree_it it1_lower_bound =
            it1->second.lower_bound(res.second);
        PDN::second_index_tree_it it1_upper_bound =
            it1->second.upper_bound(res.second);
        if (pre_it1_lower_bound == pre_it1_upper_bound &&
            pre_it1_lower_bound != pre_it1->second.begin()) {
          pre_it1_lower_bound--;
        }
        if (it1_lower_bound == it1_upper_bound &&
            it1_lower_bound != it1->second.begin()) {
          it1_lower_bound--;
        }
        if ((res.second <= pre_it1_lower_bound->second.point_end_x() &&
             pre_it1_lower_bound->second.get_payload().need_fix) ||
            (res.second <= it1_lower_bound->second.point_end_x() &&
             it1_lower_bound->second.get_payload().need_fix)) {
          int group_mid_x =
              max(res.second, start_index_1 + (m6_width + m6_spacing) * 3 / 2);
          group_mid_x =
              min(group_mid_x,
                  m6_lower_bound->first - (m6_width + m6_spacing) * 3 / 2);
          insert_metal_list.push_back(PDN_METAL(
              (group_mid_x - m6_spacing / 2 - m6_width / 2) - m6_width / 2,
              pre_it1->first,
              (group_mid_x - m6_spacing / 2 - m6_width / 2) + m6_width / 2,
              it1->first,
              m6.get_metal_layer(),
              m6.get_horizontal_vertical(),
              string("Power")));
          insert_metal_list.push_back(PDN_METAL(
              (group_mid_x + m6_spacing / 2 + m6_width / 2) - m6_width / 2,
              pre_it1->first,
              (group_mid_x + m6_spacing / 2 + m6_width / 2) + m6_width / 2,
              it1->first,
              m6.get_metal_layer(),
              m6.get_horizontal_vertical(),
              string("Ground")));
        }
      }
      cout << "#" << endl;
    }
    PDN::first_index_tree_it pre_it2;
    for (PDN::first_index_tree_it it2 = m6_lower_bound;
         it2 != m6_upper_bound && it2 != m6.first_tree_end();) {
      pre_it2 = it2;
      it2++;
      if (it2 == m6.first_tree_end()) {
        break;
      }
      if (pre_it2->first + m6_width * 3 + m6_spacing * 3 >= it2->first) {
        continue;
      }
      // map_2d::const_iterator y_upper_bound_it =
      // M1_gradient_map.upper_bound(it1->first);
      // for (map_2d::const_iterator y_it =
      // M1_gradient_map.lower_bound(pre_it1->first);
      //    y_it != y_upper_bound_it && y_it != M1_gradient_map.end();
      //    y_it++) {
      //  map_1d::const_iterator x_upper_bound_it =
      // y_it->second.upper_bound(it2->first);
      //  map_1d::const_iterator pre_x_it;
      //  for (map_1d::const_iterator x_it =
      // y_it->second.lower_bound(pre_it2->first);
      //      x_it != x_upper_bound_it && x_it != y_it->second.end();) {
      //      pre_x_it = x_it;
      //      x_it++;
      //      if (x_it == y_it->second.end()) {
      //        break;
      //      }
      //      if ((pre_x_it->second * x_it->second) < 0
      //          && pre_x_it->second > x_it->second) {
      //        cout << "peak: " << pre_x_it->first << " "
      //          << y_it->first << " "
      //          << pre_x_it->second << " -> "
      //          << x_it->first << " "
      //          << y_it->first << " "
      //          << x_it->second
      //          << endl;
      //      }
      //  }
      //}
      pair<bool, int> res = find_voltage_peak(M1_gradient_map,
                                              pre_it2->first,
                                              pre_it1->first,
                                              it2->first,
                                              it1->first);
      if (res.first) {
        // PDN::second_index_tree_it vdd1_lower_bound =
        // vdd1_it->second.lower_bound(res.second);
        // PDN::second_index_tree_it vdd1_upper_bound =
        // vdd1_it->second.upper_bound(res.second);
        // PDN::second_index_tree_it vdd2_lower_bound =
        // vdd2_it->second.lower_bound(res.second);
        // PDN::second_index_tree_it vdd2_upper_bound =
        // vdd2_it->second.upper_bound(res.second);
        // if (vdd1_lower_bound == vdd1_upper_bound
        //  && vdd1_lower_bound != vdd1_it->second.begin()) {
        //  vdd1_lower_bound--;
        //}
        // if (vdd2_lower_bound == vdd2_upper_bound
        //  && vdd2_lower_bound != vdd2_it->second.begin()) {
        //  vdd2_lower_bound--;
        //}
        // if ((res.second <= vdd1_lower_bound->second.point_end_x() &&
        //      vdd1_lower_bound->second.get_payload().need_fix) ||
        //  (res.second <= vdd2_lower_bound->second.point_end_x() &&
        //      vdd2_lower_bound->second.get_payload().need_fix)) {
        //  insert_metal_list.push_back(metal(
        //}
        // PDN::second_index_tree_it gnd1_lower_bound =
        // gnd1_it->second.lower_bound(res.second);
        // PDN::second_index_tree_it gnd1_upper_bound =
        // gnd1_it->second.upper_bound(res.second);
        // PDN::second_index_tree_it gnd2_lower_bound =
        // gnd2_it->second.lower_bound(res.second);
        // PDN::second_index_tree_it gnd2_upper_bound =
        // gnd2_it->second.upper_bound(res.second);
        // if (gnd1_lower_bound == gnd1_upper_bound
        //  && gnd1_lower_bound != gnd1_it->second.begin()) {
        //  gnd1_lower_bound--;
        //}
        // if (gnd2_lower_bound == gnd2_upper_bound
        //  && gnd2_lower_bound != gnd2_it->second.begin()) {
        //  gnd2_lower_bound--;
        //}
        PDN::second_index_tree_it pre_it1_lower_bound =
            pre_it1->second.lower_bound(res.second);
        PDN::second_index_tree_it pre_it1_upper_bound =
            pre_it1->second.upper_bound(res.second);
        PDN::second_index_tree_it it1_lower_bound =
            it1->second.lower_bound(res.second);
        PDN::second_index_tree_it it1_upper_bound =
            it1->second.upper_bound(res.second);
        if (pre_it1_lower_bound == pre_it1_upper_bound &&
            pre_it1_lower_bound != pre_it1->second.begin()) {
          pre_it1_lower_bound--;
        }
        if (it1_lower_bound == it1_upper_bound &&
            it1_lower_bound != it1->second.begin()) {
          it1_lower_bound--;
        }
        if ((res.second <= pre_it1_lower_bound->second.point_end_x() &&
             pre_it1_lower_bound->second.get_payload().need_fix) ||
            (res.second <= it1_lower_bound->second.point_end_x() &&
             it1_lower_bound->second.get_payload().need_fix)) {
          int group_mid_x =
              max(res.second, pre_it2->first + (m6_width + m6_spacing) * 3 / 2);
          group_mid_x =
              min(group_mid_x, it2->first - (m6_width + m6_spacing) * 3 / 2);
          insert_metal_list.push_back(PDN_METAL(
              (group_mid_x - m6_spacing / 2 - m6_width / 2) - m6_width / 2,
              pre_it1->first,
              (group_mid_x - m6_spacing / 2 - m6_width / 2) + m6_width / 2,
              it1->first,
              m6.get_metal_layer(),
              m6.get_horizontal_vertical(),
              string("Power")));
          insert_metal_list.push_back(PDN_METAL(
              (group_mid_x + m6_spacing / 2 + m6_width / 2) - m6_width / 2,
              pre_it1->first,
              (group_mid_x + m6_spacing / 2 + m6_width / 2) + m6_width / 2,
              it1->first,
              m6.get_metal_layer(),
              m6.get_horizontal_vertical(),
              string("Ground")));
        }
      }
      cout << "#" << endl;
    }
    // end_index_1 > right-most m6 metal
    if (m6_upper_bound == m6.first_tree_end()) {
      PDN::first_index_tree_it m6_tail = m6.first_tree_end();
      m6_tail--;
      if (m6_tail->first + m6_width * 3 + m6_spacing * 3 >= end_index_1) {
        continue;
      }
      // map_2d::const_iterator y_upper_bound_it =
      // M1_gradient_map.upper_bound(it1->first);
      // for (map_2d::const_iterator y_it =
      // M1_gradient_map.lower_bound(pre_it1->first);
      //    y_it != y_upper_bound_it && y_it != M1_gradient_map.end();
      //    y_it++) {
      //  map_1d::const_iterator x_upper_bound_it =
      // y_it->second.upper_bound(end_index_1);
      //  map_1d::const_iterator pre_x_it;
      //  for (map_1d::const_iterator x_it =
      // y_it->second.lower_bound(m6_tail->first);
      //      x_it != x_upper_bound_it && x_it != y_it->second.end();) {
      //      pre_x_it = x_it;
      //      x_it++;
      //      if (x_it == y_it->second.end()) {
      //        break;
      //      }
      //      if ((pre_x_it->second * x_it->second) < 0
      //          && pre_x_it->second > x_it->second) {
      //        cout << "peak: " << pre_x_it->first << " "
      //          << y_it->first << " "
      //          << pre_x_it->second << " -> "
      //          << x_it->first << " "
      //          << y_it->first << " "
      //          << x_it->second
      //          << endl;
      //      }
      //  }
      //}
      pair<bool, int> res = find_voltage_peak(M1_gradient_map,
                                              m6_tail->first,
                                              pre_it1->first,
                                              end_index_1,
                                              it1->first);
      if (res.first) {
        // PDN::second_index_tree_it vdd1_lower_bound =
        // vdd1_it->second.lower_bound(res.second);
        // PDN::second_index_tree_it vdd1_upper_bound =
        // vdd1_it->second.upper_bound(res.second);
        // PDN::second_index_tree_it vdd2_lower_bound =
        // vdd2_it->second.lower_bound(res.second);
        // PDN::second_index_tree_it vdd2_upper_bound =
        // vdd2_it->second.upper_bound(res.second);
        // if (vdd1_lower_bound == vdd1_upper_bound
        //  && vdd1_lower_bound != vdd1_it->second.begin()) {
        //  vdd1_lower_bound--;
        //}
        // if (vdd2_lower_bound == vdd2_upper_bound
        //  && vdd2_lower_bound != vdd2_it->second.begin()) {
        //  vdd2_lower_bound--;
        //}
        // if ((res.second <= vdd1_lower_bound->second.point_end_x() &&
        //      vdd1_lower_bound->second.get_payload().need_fix) ||
        //  (res.second <= vdd2_lower_bound->second.point_end_x() &&
        //      vdd2_lower_bound->second.get_payload().need_fix)) {
        //  insert_metal_list.push_back(metal(
        //}
        // PDN::second_index_tree_it gnd1_lower_bound =
        // gnd1_it->second.lower_bound(res.second);
        // PDN::second_index_tree_it gnd1_upper_bound =
        // gnd1_it->second.upper_bound(res.second);
        // PDN::second_index_tree_it gnd2_lower_bound =
        // gnd2_it->second.lower_bound(res.second);
        // PDN::second_index_tree_it gnd2_upper_bound =
        // gnd2_it->second.upper_bound(res.second);
        // if (gnd1_lower_bound == gnd1_upper_bound
        //  && gnd1_lower_bound != gnd1_it->second.begin()) {
        //  gnd1_lower_bound--;
        //}
        // if (gnd2_lower_bound == gnd2_upper_bound
        //  && gnd2_lower_bound != gnd2_it->second.begin()) {
        //  gnd2_lower_bound--;
        //}
        PDN::second_index_tree_it pre_it1_lower_bound =
            pre_it1->second.lower_bound(res.second);
        PDN::second_index_tree_it pre_it1_upper_bound =
            pre_it1->second.upper_bound(res.second);
        PDN::second_index_tree_it it1_lower_bound =
            it1->second.lower_bound(res.second);
        PDN::second_index_tree_it it1_upper_bound =
            it1->second.upper_bound(res.second);
        if (pre_it1_lower_bound == pre_it1_upper_bound &&
            pre_it1_lower_bound != pre_it1->second.begin()) {
          pre_it1_lower_bound--;
        }
        if (it1_lower_bound == it1_upper_bound &&
            it1_lower_bound != it1->second.begin()) {
          it1_lower_bound--;
        }
        if ((res.second <= pre_it1_lower_bound->second.point_end_x() &&
             pre_it1_lower_bound->second.get_payload().need_fix) ||
            (res.second <= it1_lower_bound->second.point_end_x() &&
             it1_lower_bound->second.get_payload().need_fix)) {
          int group_mid_x =
              max(res.second, m6_tail->first + (m6_width + m6_spacing) * 3 / 2);
          group_mid_x =
              min(group_mid_x, end_index_1 - (m6_width + m6_spacing) * 3 / 2);
          insert_metal_list.push_back(PDN_METAL(
              (group_mid_x - m6_spacing / 2 - m6_width / 2) - m6_width / 2,
              pre_it1->first,
              (group_mid_x - m6_spacing / 2 - m6_width / 2) + m6_width / 2,
              it1->first,
              m6.get_metal_layer(),
              m6.get_horizontal_vertical(),
              string("Power")));
          insert_metal_list.push_back(PDN_METAL(
              (group_mid_x + m6_spacing / 2 + m6_width / 2) - m6_width / 2,
              pre_it1->first,
              (group_mid_x + m6_spacing / 2 + m6_width / 2) + m6_width / 2,
              it1->first,
              m6.get_metal_layer(),
              m6.get_horizontal_vertical(),
              string("Ground")));
        }
      }
      cout << "#" << endl;
    }
  }
  for (list<PDN_METAL>::iterator metal_it = insert_metal_list.begin();
       metal_it != insert_metal_list.end();
       metal_it++) {
    m6.insert(*metal_it);
    cout << "INSERT M6 " << *metal_it << endl;
  }
}

void scale_m7_width(PDN& m7,
                    PDN& mrdl,
                    const list<int>& idx_list,
                    const map_2d& M7_gradient_map) {
  for (PDN::first_index_tree_it it1 = m7.first_tree_begin();
       it1 != m7.first_tree_end();
       it1++) {
    // bool need_fix = false;
    // string current_net_type;
    PDN::second_index_tree_it need_fix_it = it1->second.end();
    for (PDN::second_index_tree_it it2 = it1->second.begin();
         it2 != it1->second.end();) {
      // identifiy current M7 need IR fix
      if (it2->second.get_payload().need_fix) {
        // need_fix_it = it2;
        // determinate width scaling range
        PDN::first_index_tree_it mrdl_lower_bound =
            mrdl.lower_bound_tree(it2->second.point_start_x());
        PDN::first_index_tree_it mrdl_upper_bound =
            mrdl.upper_bound_tree(it2->second.point_end_x());
        if (mrdl_lower_bound == mrdl_upper_bound &&
            mrdl_lower_bound != mrdl.first_tree_begin()) {
          mrdl_lower_bound--;
        }
        while ((mrdl_lower_bound != mrdl.first_tree_begin()) &&
               (mrdl_lower_bound->second.begin()->second.net_type() !=
                it2->second.net_type())) {
          mrdl_lower_bound--;
        }
        while ((mrdl_upper_bound != mrdl.first_tree_end()) &&
               (mrdl_upper_bound->second.begin()->second.net_type() !=
                it2->second.net_type())) {
          mrdl_upper_bound++;
        }
        int llx = (mrdl_lower_bound->second.begin()->second.net_type() !=
                   it2->second.net_type())
                      ? it1->second.begin()->second.point_start_x()
                      : mrdl_lower_bound->first;
        PDN::second_index_tree_it m7_tail = it1->second.end();
        m7_tail--;
        int urx =
            (mrdl_upper_bound == mrdl.first_tree_end()) ||
                    (mrdl_upper_bound->second.begin()->second.net_type() !=
                     it2->second.net_type())
                ? m7_tail->second.point_end_x()
                : mrdl_upper_bound->first;
        // find center point
        pair<bool, int> res = find_voltage_peak(M7_gradient_map,
                                                llx,
                                                it2->second.start_y(),
                                                urx,
                                                it2->second.end_y());
        // scaling M7 width
        PDN::second_index_tree_it m7_scale_start = it1->second.lower_bound(llx);
        if (m7_scale_start == it1->second.upper_bound(llx) &&
            m7_scale_start != it1->second.begin()) {
          m7_scale_start--;
        }
        // find the m7 next to mrdl_upper_bound as end() iterator
        PDN::second_index_tree_it m7_scale_end = it1->second.lower_bound(urx);
        for (PDN::second_index_tree_it m7_it = m7_scale_start;
             m7_it != m7_scale_end;
             m7_it++) {
          int m7_mid_x =
              (m7_it->second.point_start_x() + m7_it->second.point_end_x()) / 2;
          // calc scale ratio
          float m7_scale_ratio = 1.0;
          if (res.first) {
            if (m7_it->second.point_start_x() <= llx ||
                m7_it->second.point_end_x() >= urx) {
              m7_scale_ratio = m7_max_scale_ratio;
            } else if (m7_mid_x > llx && m7_mid_x <= res.second) {
              m7_scale_ratio = m7_max_scale_ratio + (1 - m7_max_scale_ratio) *
                                                        (m7_mid_x - llx) /
                                                        (res.second - llx);
            } else if (m7_mid_x < urx && m7_mid_x > res.second) {
              m7_scale_ratio = 1 + (m7_max_scale_ratio - 1) *
                                       (m7_mid_x - res.second) /
                                       (urx - res.second);
            }
          } else {
            if (llx == it1->second.begin()->second.point_start_x()) {
              m7_scale_ratio =
                  1 + (m7_max_scale_ratio - 1) * (m7_mid_x - llx) / (urx - llx);
            } else if (urx == m7_tail->second.point_end_x()) {
              m7_scale_ratio = m7_max_scale_ratio + (1 - m7_max_scale_ratio) *
                                                        (m7_mid_x - llx) /
                                                        (urx - llx);
            }
          }
          // scaling metal
          cout << "PROCESSING X" << m7_scale_ratio << " "
               << m7_it->second.point_start_x() << " "
               << m7_it->second.point_start_y() << " "
               << m7_it->second.point_end_x() << " "
               << m7_it->second.point_end_y() << " "
               << m7_it->second.point_width() << endl;
          m7_it->second.shrink_extend(
              0,
              (m7_scale_ratio * m7_width / 2) - m7_it->second.point_width() / 2,
              0,
              (m7_scale_ratio * m7_width / 2) -
                  m7_it->second.point_width() / 2);
          cout << "RESULT " << m7_it->second.point_start_x() << " "
               << m7_it->second.point_start_y() << " "
               << m7_it->second.point_end_x() << " "
               << m7_it->second.point_end_y() << " "
               << m7_it->second.point_width() << endl;
        }
        // starting from the m7 next to mrdl_upper_bound
        it2 = m7_scale_end;
      } else {
        it2++;
      }
    }
    // if(need_fix_it == it1->second.end()) {
    //  continue;
    //}
  }
}
// void gen_voltage_hotspot(list<rect>& hotspot_list, const map_2d& ir_map) {
//  int temp_llx;
//  int temp_lly;
//  int temp_urx;
//  int temp_ury;
//
//  for (map_2d::iterator y_it = ir_map.begin();
//        y_it != ir_map.end(); y_it++) {
//    for (map_1d::iterator x_it = y_it->begin();
//          x_it != y_it->end(); x_it++) {
//
//    }
//  }
//}
// void import_ir_map(map_2d& ir_map, istream& ir_map_file) {
//  string line;
//  int x;
//  int y;
//  float value;
//
//  while (getline(ir_map_file, line)) {
//    stringstream file_line(line);
//    char buf[256];
//    file_line.getline(buf, 256, '_');
//    x = atoi(buf);
//    file_line.getline(buf, 256, ',');
//    y = atoi(buf);
//    file_line.getline(buf, 256);
//    value = atof(buf);
//
//    ir_map[y][x] = value;
//  }
//}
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
      PDN::first_index_tree_it first_lower_bound =
          pdn_it->lower_bound_tree(first_idx);
      PDN::first_index_tree_it first_upper_bound =
          pdn_it->upper_bound_tree(first_idx);
      if (first_upper_bound == first_lower_bound) {
        if (first_lower_bound != pdn_it->first_tree_begin()) {
          first_lower_bound--;
        }
        if (first_upper_bound != pdn_it->first_tree_end()) {
          first_upper_bound++;
        }
      }
      for (PDN::first_index_tree_it first_it = first_lower_bound;
           first_it != first_upper_bound &&
               first_it != pdn_it->first_tree_end();
           first_it++) {
        PDN::second_index_tree_it second_lower_bound =
            first_it->second.lower_bound(second_idx);
        PDN::second_index_tree_it second_upper_bound =
            first_it->second.upper_bound(second_idx);
        if (second_upper_bound == second_lower_bound) {
          if (second_lower_bound != first_it->second.begin()) {
            second_lower_bound--;
          }
          // if (second_upper_bound != first_it->second.end()) {
          //  second_upper_bound++;
          //}
        }
        // second_upper_bound++;
        for (PDN::second_index_tree_it second_it = second_lower_bound;
             second_it != second_upper_bound &&
                 second_it != first_it->second.end();
             second_it++) {
          // if(abs(second_it->second.get_payload()) > abs(value)) {
          // second_it->second.get_payload().ir_map_list.push_back(ir_map::ir_map_element(x,
          // y, value));
          //}
          int tail = (pdn_it->get_horizontal_vertical() == pdn_model::vertical)
                         ? second_it->second.point_end_y()
                         : second_it->second.point_end_x();
          if (second_idx <= tail) {
            second_it->second.get_payload().ir_map_list.push_back(temp);
            if (temp.value > threshold_drop_ratio) {
              second_it->second.get_payload().need_fix = true;
            }
          }
        }
      }
    }
  }
}
void import_ir_gradient_map(map_2d& ir_gradient, istream& ir_gradient_file) {
  string line;
  int x;
  int y;
  float value;

  map_2d::iterator first_it = ir_gradient.begin();
  map_1d::iterator second_it;

  while (getline(ir_gradient_file, line)) {
    stringstream file_line(line);
    char buf[256];
    file_line.getline(buf, 256, '_');
    x = atoi(buf);
    file_line.getline(buf, 256, ',');
    y = atoi(buf);
    file_line.getline(buf, 256);
    value = atof(buf);
    // speed up version of 'ir_gradient[y][x] = value;'
    map_2d::iterator result_it =
        ir_gradient.insert(first_it, make_pair(y, map_1d()));
    if (result_it != first_it) {
      first_it = result_it;
      second_it = result_it->second.begin();
    }
    second_it = first_it->second.insert(second_it, make_pair(x, value));
  }

  // unsigned count = 0;
  // for (map_2d::iterator y_it = ir_gradient.begin();
  //      y_it != ir_gradient.end(); y_it++) {
  //  for (map_1d::iterator x_it = y_it->second.begin();
  //        x_it != y_it->second.end(); x_it++) {
  //    count++;
  //  }
  //}
  // cout << count << endl;
}
