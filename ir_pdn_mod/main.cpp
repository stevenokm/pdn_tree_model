
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <list>
#include <vector>

#include <boost/program_options/options_description.hpp>
#include <boost/program_options/variables_map.hpp>
#include <boost/program_options/parsers.hpp>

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

// typedef pdn_tree<list< typename ir_map > > PDN;

namespace po = boost::program_options;

int main(int argc, char** argv) {

  ifstream pdn_block_file;
  ofstream pdn_block_output_file;
  ifstream row_block_header_file;
  ofstream spice_file;
  ofstream row_block_output_file;
  ifstream ir_map_file;
  ifstream ir_gradient_m1_file;
  ifstream ir_gradient_m7_file;
  bool spice_use_output = false;
  bool row_use_cout = false;
  bool pdn_use_cout = false;
  bool use_ir_map = false;
  bool use_ir_gradient_map = false;

  // Declare the supported options.
  po::options_description desc("Allowed options");
  desc.add_options()("help", "produce help message")(
      "row_block_header",
      po::value<string>(),
      "set row block header file path")(
      "row_block_via_output",
      po::value<string>(),
      "set row block via only output file path")(
      "ir_map", po::value<string>(), "set ir map file path")(
      "ir_gradient_m7",
      po::value<string>(),
      "set M7 ir gradient map file path")("ir_gradient_m1",
                                          po::value<string>(),
                                          "set M7 i1 gradient map file path")(
      "pdn_block", po::value<string>(), "set pdn block file path")(
      "pdn_block_output",
      po::value<string>(),
      "set pdn block output file path")(
      "spice", po::value<string>(), "set spice file path");

  po::variables_map vm;
  po::store(po::parse_command_line(argc, argv, desc), vm);
  po::notify(vm);

  if (vm.count("help")) {
    cout << desc << "\n";
    return 1;
  }

  if (vm.count("pdn_block")) {
    cout << "# PDN block file path is " << vm["pdn_block"].as<string>() << endl;
    pdn_block_file.open(vm["pdn_block"].as<string>().c_str());
    if (!pdn_block_file.is_open()) {
      cerr << "Cannot open file " << vm["pdn_block"].as<string>() << endl;
      return 1;
    }
  } else {
    cout << "# PDN block file path is not set.\n";
    return 0;
  }

  if (vm.count("row_block_header")) {
    cout << "# Row block header file path is "
         << vm["row_block_header"].as<string>() << endl;
    row_block_header_file.open(vm["row_block_header"].as<string>().c_str());
    if (!row_block_header_file.is_open()) {
      cerr << "Cannot open file " << vm["row_block_header"].as<string>()
           << endl;
      return 1;
    }
  } else {
    cout << "# Row block header file path is not set.\n";
    return 0;
  }

  if (vm.count("spice")) {
    spice_file.open(vm["spice"].as<string>().c_str());
    if (!spice_file.is_open()) {
      cerr << "Cannot open file " << vm["spice"].as<string>().c_str()
           << ". Redirect to stdout." << endl;
      spice_use_output = true;
    } else {
      spice_use_output = false;
    }
  } else {
    cerr << "Spcie output is not specified. Redirect to stdout." << endl;
    spice_use_output = true;
  }
  ostream& spice_stream = (spice_use_output ? cout : spice_file);

  if (vm.count("row_block_via_output")) {
    row_block_output_file.open(vm["row_block_via_output"].as<string>().c_str());
    if (!row_block_output_file.is_open()) {
      cerr << "Cannot open file "
           << vm["row_block_via_output"].as<string>().c_str()
           << ". Redirect to stdout." << endl;
      row_use_cout = true;
    } else {
      row_use_cout = false;
    }
  } else {
    cerr << "Row block output is not specified. Redirect to stdout." << endl;
    row_use_cout = true;
  }
  ostream& row_block_output_stream =
      (row_use_cout ? cout : row_block_output_file);

  if (vm.count("pdn_block_output")) {
    pdn_block_output_file.open(vm["pdn_block_output"].as<string>().c_str());
    if (!pdn_block_output_file.is_open()) {
      cerr << "Cannot open file " << vm["pdn_block_output"].as<string>().c_str()
           << ". Redirect to stdout." << endl;
      pdn_use_cout = true;
    } else {
      pdn_use_cout = false;
    }
  } else {
    cerr << "PDN block output is not specified. Redirect to stdout." << endl;
    pdn_use_cout = true;
  }
  ostream& pdn_block_output_stream =
      (pdn_use_cout ? cout : pdn_block_output_file);

  if (vm.count("ir_map")) {
    cout << "# IR drop file path is " << vm["ir_map"].as<string>() << endl;
    ir_map_file.open(vm["ir_map"].as<string>().c_str());
    if (!ir_map_file.is_open()) {
      cerr << "Cannot open file " << vm["ir_map"].as<string>().c_str() << endl;
      use_ir_map = false;
    } else {
      use_ir_map = true;
    }
  } else {
    cerr << "IR map is not specified." << endl;
    use_ir_map = false;
  }

  if (vm.count("ir_gradient_m1") && vm.count("ir_gradient_m7")) {
    cout << "# IR drop gradient on M1 file path is "
         << vm["ir_gradient_m1"].as<string>() << endl;
    ir_gradient_m1_file.open(vm["ir_gradient_m1"].as<string>().c_str());
    if (!ir_gradient_m1_file.is_open()) {
      cerr << "Cannot open file " << vm["ir_gradient_m1"].as<string>().c_str()
           << endl;
      use_ir_gradient_map = false;
    } else {
      use_ir_gradient_map = true;
    }
    cout << "# IR drop gradient on M7 file path is "
         << vm["ir_gradient_m7"].as<string>() << endl;
    ir_gradient_m7_file.open(vm["ir_gradient_m7"].as<string>().c_str());
    if (!ir_gradient_m7_file.is_open()) {
      cerr << "Cannot open file " << vm["ir_gradient_m7"].as<string>().c_str()
           << endl;
      use_ir_gradient_map = false;
    } else {
      use_ir_gradient_map = true;
    }
  } else {
    cerr << "IR gradient map is not specified." << endl;
    use_ir_gradient_map = false;
  }

  // define layer structure
  vector<string> pdn_layers;
  vector<orientation> layers_orientation;
  list<list<string> > vias_lists;
  pdn_init_conf(pdn_layers, layers_orientation, vias_lists);

  list<PDN> pdns_list;
  pdns_list = parse_pdn_block(
      pdn_block_file, pdn_layers, layers_orientation, pdn_block_output_stream);
  list<PDN>::iterator pdn_it = pdns_list.begin();

  pdn_it = pdns_list.begin();
  cout << "# before area" << endl;
  for (pdn_it++; pdn_it != pdns_list.end(); pdn_it++) {
    cout << "# " << pdn_layers[pdn_it->get_metal_layer()]
         << " AREA: " << pdn_it->metal_area() << endl;
  }

  // do something on here
  // split M7 by M6 to grid
  pdn_it = pdns_list.begin();
  pdn_it++;  // M6
  list<PDN>::iterator target_pdn_it = pdns_list.end();
  target_pdn_it--;
  target_pdn_it--;  // M7
  list<int> idx_list;
  for (PDN::first_index_tree_it idx_it = pdn_it->first_tree_begin();
       idx_it != pdn_it->first_tree_end();
       idx_it++) {
    idx_list.push_back(idx_it->first);
  }
  pdn_to_grid(*target_pdn_it, idx_list);
  // import ir map
  // map_2d ir_map;
  map_2d m1_gradient_map;
  map_2d m7_gradient_map;

  if (use_ir_map) {
    import_ir_map(pdns_list, ir_map_file);
    // gen_voltage_hotspot(hotspot_list, ir_map);
    // mod PDN
    if (use_ir_gradient_map) {
      import_ir_gradient_map(m1_gradient_map, ir_gradient_m1_file);
      import_ir_gradient_map(m7_gradient_map, ir_gradient_m7_file);
      mod_pdn_block_list(pdns_list, m1_gradient_map, m7_gradient_map);
    }
  }
  // do something end here

  // print row block info
  pdn_it = pdns_list.begin();
  pdn_it++;
  gen_row_block_via(row_block_header_file,
                    *pdn_it,
                    vias_lists.front(),
                    row_block_output_stream,
                    spice_stream,
                    pdns_list.front());

  // print pdn block info
  // print .metal section
  pdn_it = pdns_list.begin();
  cout << "# after area" << endl;
  for (pdn_it++; pdn_it != pdns_list.end(); pdn_it++) {
    print_pdn_block_pdn_tree(*pdn_it,
                             pdn_layers[pdn_it->get_metal_layer()],
                             pdn_block_output_stream);
    cout << "# " << pdn_layers[pdn_it->get_metal_layer()]
         << " AREA: " << pdn_it->metal_area() << endl;
  }

  // print .via section
  // print the upper layer of follow pins
  list<list<string> >::iterator vias_list_it = vias_lists.begin();
  pdn_it = pdns_list.begin();
  list<PDN>::iterator pre_pdn_it = pdn_it;
  pdn_it++;

  list<string> upper_follow_pin_name(1, vias_list_it->back());
  if (pdn_it != pdns_list.end()) {
    gen_two_layer_via(*pre_pdn_it,
                      *pdn_it,
                      upper_follow_pin_name,
                      pdn_block_output_stream,
                      spice_stream);
  }

  // print the others vias
  vias_list_it++;
  for (; pdn_it != pdns_list.end() && vias_list_it != vias_lists.end();) {
    pre_pdn_it = pdn_it;
    pdn_it++;
    if (pdn_it != pdns_list.end()) {
      gen_two_layer_via(*pre_pdn_it,
                        *pdn_it,
                        *vias_list_it,
                        pdn_block_output_stream,
                        spice_stream);
    }
    vias_list_it++;
  }

  pdn_block_file.close();
  pdn_block_output_file.close();
  row_block_header_file.close();
  spice_file.close();
  row_block_output_file.close();

  return 0;
}
