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

namespace po = boost::program_options;

const int sample_x_stepping = 100;
const int sample_start_time = 150; // ps
const int sample_end_time = 250; // ps
const int m1_width = 60; // nm


// define layer structure
void pdn_init_conf(
    vector<string>& pdn_layers,
    vector<orientation>& layers_orientation,
    list< list<string> >& vias_lists
    )
{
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

void print_vias(
        int x,
        int y,
        list<string>& via_list,
        ostream& to_file,
        ostream& sample_spice_file
        )
{
    to_file.precision(3);
    to_file << std::fixed;
    for(list<string>::iterator it = via_list.begin();
            it != via_list.end();
            it++) {
        to_file << ".via " << (float) x / 1000 << " "
            << (float) y / 1000    << " "
            << *it << endl;
        // template Nv6_18327251699464
        stringstream via_name;
        via_name << *it << x << "_" << y;
        // template .MEAS TRAN voltage_avg_nf12/u2/clk_r_REG109470_S11 AVG V(Nf12/u4/clk_r_REG107740_S9) FROM=150ps TO=250ps
        sample_spice_file << ".MEAS TRAN voltage_avg_" << via_name.str()
            << " AVG V(" << via_name.str() << ") "
            << "FROM=" << sample_start_time << "ps "
            << "TO=" << sample_end_time << "ps"
            << endl;
    }
}

void print_stack_vias(
        int x,
        int y,
        list<string>& via_list,
        ostream& to_file,
        ostream& sample_spice_file
        )
{
    for(list<string>::iterator it = via_list.begin();
            it != via_list.end();
            it++) {
        to_file << ".via " << (float) x / 1000 << " "
            << (float) y / 1000    << " "
            << *it << endl;
    }
    // template Nv6_18327251699464
    stringstream via_name;
    via_name << "Nv1_" << x << "_" << y;
    // template .MEAS TRAN voltage_avg_nf12/u2/clk_r_REG109470_S11 AVG V(Nf12/u4/clk_r_REG107740_S9) FROM=150ps TO=250ps
    sample_spice_file << ".MEAS TRAN voltage_avg_" << via_name.str()
        << " AVG V(" << via_name.str() << ") "
        << "FROM=" << sample_start_time << "ps "
        << "TO=" << sample_end_time << "ps"
        << endl;
}

void gen_row_block_via(
        istream& row_block_header_file,
        pdn_tree last_layer_PDN,
        list<string>& via_list,
        ostream& row_block_output_file,
        ostream& sample_spice_file,
        pdn_tree& pg_rail
        )
{
    string line;
    int row_block_llx;
    int row_block_lly;
    int row_block_urx;
    int row_block_ury;
    int pg_pattern;
    int state = 0;

    while(getline(row_block_header_file, line)) {
        stringstream file_line(line);
        string token;
        float temp_float;

        file_line >> token;
        row_block_output_file << "# ";
        if(token == ".row_block") {
            file_line >> temp_float;
            row_block_llx = temp_float * 1000;
            file_line >> temp_float;
            row_block_lly = temp_float * 1000;
            file_line >> temp_float;
            row_block_urx = temp_float * 1000;
            file_line >> temp_float;
            row_block_ury = temp_float * 1000;
            row_block_output_file << "row block ((" << row_block_llx << " " << row_block_lly << ") "
                << "(" << row_block_urx << " " << row_block_ury << "))";

            state = 1;
        } else if (token == ".pg_pattern") {
            file_line >> token;
            if(token == "PGP") {
                pg_pattern = 0;
            } else if (token == "GPG") {
                pg_pattern = 1;
            } else {
                pg_pattern = 2;
            }
            row_block_output_file << "pg pattern: " << pg_pattern;

            if(state == 1) {
                state = 2;
            } else {
                state = 0;
            }
        } else {
            row_block_output_file << token;
            state = 0;
        }

        file_line >> token;
        while(!file_line.eof()) {
            row_block_output_file << token;
            file_line >> token;
        }
        row_block_output_file << endl;

        row_block_output_file << line << endl;

        if(state == 2) {
            //TODO: the upper row's sample points are not output
            int row_block_mid_y = (row_block_lly + row_block_ury) / 2;
            int x_stepping = sample_x_stepping;
            int current_x = row_block_llx + x_stepping;
            list<string> sample_via(1, via_list.front());
            stringstream temp_ss;

            row_block_output_file.precision(3);
            row_block_output_file << std::fixed;
            for(pdn_tree::iterator it = last_layer_PDN.begin();
                    it != last_layer_PDN.end();
                    it++) {
                if( it->point_start_x() > row_block_llx
                        && it->point_start_x() < row_block_urx ) {
                    // add sampling vias
                    for(; current_x < it->point_start_x();
                            current_x += x_stepping) {
                        print_stack_vias(
                                current_x,
                                row_block_lly,
                                sample_via,
                                row_block_output_file,
                                sample_spice_file
                                );
                        print_stack_vias(
                                current_x,
                                row_block_mid_y,
                                sample_via,
                                row_block_output_file,
                                sample_spice_file
                                );
                        print_stack_vias(
                                current_x,
                                row_block_ury,
                                sample_via,
                                row_block_output_file,
                                temp_ss // drop upper sample point
                                );
                    }
                    if(current_x == it->point_start_x()) {
                        current_x += x_stepping;
                    }
                    // add follow pins via
                    if(it->net_type() == "Power") {
                        switch(pg_pattern) {
                            case 0:
                                print_stack_vias(
                                        it->point_start_x(),
                                        row_block_lly,
                                        via_list,
                                row_block_output_file,
                                        sample_spice_file
                                        );
                                print_stack_vias(
                                        it->point_start_x(),
                                        row_block_ury,
                                        via_list,
                                row_block_output_file,
                                        temp_ss // drop upper sample point
                                        );
                                break;
                            case 1:
                                print_stack_vias(
                                        it->point_start_x(),
                                        row_block_mid_y,
                                        via_list,
                                row_block_output_file,
                                        sample_spice_file
                                        );
                                break;
                            default:
                                break;
                        }
                    } else if(it->net_type() == "Ground") {
                        switch(pg_pattern) {
                            case 0:
                                print_stack_vias(
                                        it->point_start_x(),
                                        row_block_mid_y,
                                        via_list,
                                row_block_output_file,
                                        sample_spice_file
                                        );
                                break;
                            case 1:
                                print_stack_vias(
                                        it->point_start_x(),
                                        row_block_lly,
                                        via_list,
                                row_block_output_file,
                                        sample_spice_file
                                        );
                                print_stack_vias(
                                        it->point_start_x(),
                                        row_block_ury,
                                        via_list,
                                row_block_output_file,
                                        temp_ss // drop upper sample point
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
            for(; current_x < row_block_urx; current_x += x_stepping) {
                print_stack_vias(
                        current_x, 
                        row_block_lly, 
                        sample_via, 
                        row_block_output_file,
                        sample_spice_file
                        );
                print_stack_vias(
                        current_x, 
                        row_block_mid_y, 
                        sample_via,
                        row_block_output_file,
                        sample_spice_file
                        );
                print_stack_vias(
                        current_x, 
                        row_block_ury, 
                        sample_via, 
                        row_block_output_file,
                        temp_ss
                        ); // drop upper sample point
            }

            // generate metal 1
            switch(pg_pattern) {
                case 0:
                    pg_rail.insert(
                            row_block_llx, 
                            row_block_lly - m1_width/2, 
                            row_block_urx, 
                            row_block_lly + m1_width/2, 
                            string("Power")
                            );
                    pg_rail.insert(
                            row_block_llx, 
                            row_block_mid_y - m1_width/2, 
                            row_block_urx, 
                            row_block_mid_y + m1_width/2, 
                            string("Ground")
                            );
                    pg_rail.insert(
                            row_block_llx, 
                            row_block_ury - m1_width/2, 
                            row_block_urx, 
                            row_block_ury + m1_width/2, 
                            string("Power")
                            );
                    break;
                case 1:
                    pg_rail.insert(
                            row_block_llx, 
                            row_block_lly - m1_width/2, 
                            row_block_urx, 
                            row_block_lly + m1_width/2, 
                            string("Ground")
                            );
                    pg_rail.insert(
                            row_block_llx, 
                            row_block_mid_y - m1_width/2, 
                            row_block_urx, 
                            row_block_mid_y + m1_width/2, 
                            string("Power")
                            );
                    pg_rail.insert(
                            row_block_llx, 
                            row_block_ury - m1_width/2, 
                            row_block_urx, 
                            row_block_ury + m1_width/2, 
                            string("Ground")
                            );
                    break;
                default:
                    break;
            }
        }
    }
}

list<pdn_tree> parse_pdn_block(
        istream& pdn_block_file,
        vector<string>& pdn_layers,
        vector<pdn_model::orientation>& layers_orientation,
        ostream& pdn_block_output_file
        )
{
    string line;
    int llx;
    int lly;
    int urx;
    int ury;
    int count = 0;
    
    list<pdn_tree> pdn_list;
    for(int i = 0; i < pdn_layers.size(); i++) {
       pdn_list.push_back(pdn_tree(i,layers_orientation[i])); 
    }

    while(getline(pdn_block_file, line)) {
        stringstream file_line(line);
        string token;
        float temp_float;

        file_line >> token;
        pdn_block_output_file << "# ";
        if(token == ".pdn_block") {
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
            if(count > 0) {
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
            if( (ury - lly) <= 0 ) {
                aspect_ratio = INT_MAX;
            } else {
                aspect_ratio = (urx - llx) / (ury - lly);
            }
            pdn_block_output_file << "RATIO: " << aspect_ratio << endl
                                    << "# ";
            for(list<pdn_tree>::iterator it = pdn_list.begin();
                    it != pdn_list.end();
                    it++) {
                if(pdn_layers[it->get_metal_layer()] 
                        == temp_layer) {
                    if(aspect_ratio > 1 && it->get_horizontal_vertical() == pdn_model::horizontal 
                            || aspect_ratio < 1 && it->get_horizontal_vertical() == pdn_model::vertical)
                    {
                        pdn_tree::iterator pdn_it = it->insert(llx, lly, urx, ury, temp_net);
                        pdn_block_output_file << "INSERT " << pdn_layers[it->get_metal_layer()] << " " << *pdn_it << endl;
                    } else {
                        pdn_block_output_file << "DROP " << line << endl;
                    }
                    break;   
                }
            }
        } else if (token == ".bump") {
            pdn_block_output_file << token << endl
                << line << endl;
        } else {
            pdn_block_output_file << line << endl;
        }
    }
    return pdn_list;
}

void print_pdn_block_pdn_tree(
        pdn_tree& pdn_layer,
        const string& layer_name,
        ostream& pdn_block_output_file
        )
{
    pdn_tree::iterator pdn_it;
    pdn_block_output_file.precision(3);
    pdn_block_output_file << std::fixed;
    for(pdn_it = pdn_layer.begin();
            pdn_it != pdn_layer.end();
            pdn_it++)
    {
        pdn_block_output_file << ".metal " 
            << (float) pdn_it->start_x() / 1000 << " " 
            << (float) pdn_it->start_y() / 1000 << " " 
            << (float) pdn_it->end_x() / 1000 << " " 
            << (float) pdn_it->end_y() / 1000 << " " 
            << layer_name << " "
            << pdn_it->net_type() << endl;
    }
}

void gen_two_layer_via(
        pdn_tree PDN1,
        pdn_tree PDN2,
        list<string>& via_list,
        ostream& pdn_block_output_stream,
        ostream& sample_spice_file
        )
{
    if(PDN1.get_horizontal_vertical() == PDN2.get_horizontal_vertical()) {
        return;
    }
    for(pdn_tree::iterator it1 = PDN1.begin();
            it1 != PDN1.end();
            it1++) {

        int start_index_1;
        int end_index_1;
        if(PDN2.get_horizontal_vertical() == pdn_model::horizontal) {
            start_index_1 = it1->point_start_y();
            end_index_1 = it1->point_end_y();
        } else if (PDN2.get_horizontal_vertical() == pdn_model::vertical) {
            start_index_1 = it1->point_start_x();
            end_index_1 = it1->point_end_x();
        }

        for(pdn_tree::iterator it2 = PDN2.lower_bound(start_index_1);
                it2 != PDN2.upper_bound(end_index_1);
                it2++) {
            if(it1->net_type() == it2->net_type()) {
                if(PDN1.get_horizontal_vertical() == pdn_model::vertical) {
                    print_vias(
                            it1->point_start_x(),
                            it2->point_start_y(),
                            via_list,
                            pdn_block_output_stream,
                            sample_spice_file
                            );
                } else if (PDN1.get_horizontal_vertical() == pdn_model::horizontal) {
                    print_vias(
                            it2->point_start_x(),
                            it1->point_start_y(),
                            via_list,
                            pdn_block_output_stream,
                            sample_spice_file
                            );
                }
            }
        } 
    } 
}

int main(int argc, char** argv) {

    ifstream pdn_block_file;
    ofstream pdn_block_output_file;
    ifstream row_block_header_file;
    ofstream spice_file;
    ofstream row_block_output_file;
    bool spice_use_output = false;
    bool row_use_cout = false;
    bool pdn_use_cout = false;

    // Declare the supported options.
    po::options_description desc("Allowed options");
    desc.add_options()
        ("help", "produce help message")
        ("row_block_header", po::value<string>(), "set row block header file path")
        ("row_block_via_output", po::value<string>(), "set row block via only output file path")
        ("pdn_block", po::value<string>(), "set pdn block file path")
        ("pdn_block_output", po::value<string>(), "set pdn block output file path")
        ("spice", po::value<string>(), "set spice file path")
        ;

    po::variables_map vm;
    po::store(po::parse_command_line(argc, argv, desc), vm);
    po::notify(vm);

    if (vm.count("help")) {
        cout << desc << "\n";
        return 1;
    }
    
    if (vm.count("pdn_block")) {
        cout << "# PDN block file path is "
            << vm["pdn_block"].as<string>() << endl;
        pdn_block_file.open(vm["pdn_block"].as<string>().c_str());
        if(!pdn_block_file.is_open()){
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
        if(!row_block_header_file.is_open()){
            cerr << "Cannot open file " << vm["row_block_header"].as<string>() << endl;
            return 1;
        }
    } else {
        cout << "# Row block header file path is not set.\n";
        return 0;
    }

    if (vm.count("spice")) {
        spice_file.open(vm["spice"].as<string>().c_str());
        if(!spice_file.is_open()){
            cerr << "Cannot open file " << vm["spice"].as<string>().c_str() << ". Redirect to stdout." << endl;
            spice_use_output = true;
            //spice_stream = cout;
        } else {
            spice_use_output = false;
            //spice_stream = spice_file.;
        }
    } else {
        cerr << "Spcie output is not specified. Redirect to stdout." << endl;
        spice_use_output = true;
        //spice_stream = cout;
    }
    ostream& spice_stream = (spice_use_output ? cout : spice_file);

    if (vm.count("row_block_via_output")) {
        row_block_output_file.open(vm["row_block_via_output"].as<string>().c_str());
        if(!row_block_output_file.is_open()){
            cerr << "Cannot open file " << vm["row_block_via_output"].as<string>().c_str() << ". Redirect to stdout." << endl;
            row_use_cout = true;
            //row_block_output_stream = cout;
        } else {
            row_use_cout = false;
            //row_block_output_stream = row_block_output_file;
        }
    } else {
        cerr << "Row block output is not specified. Redirect to stdout." << endl;
        row_use_cout = true;
        //row_block_output_stream = cout;
    }
    ostream& row_block_output_stream = (row_use_cout ? cout : row_block_output_file);
    
    if (vm.count("pdn_block_output")) {
        pdn_block_output_file.open(vm["pdn_block_output"].as<string>().c_str());
        if(!pdn_block_output_file.is_open()){
            cerr << "Cannot open file " << vm["pdn_block_output"].as<string>().c_str() << ". Redirect to stdout." << endl;
            pdn_use_cout = true;
            //pdn_block_output_stream = cout;
        } else {
            pdn_use_cout = false;
            //pdn_block_output_stream = pdn_block_output_file;
        }
    } else {
        cerr << "PDN block output is not specified. Redirect to stdout." << endl;
        pdn_use_cout = true;
        //pdn_block_output_stream = cout;
    }
    ostream& pdn_block_output_stream = (pdn_use_cout ? cout : pdn_block_output_file);

    // define layer structure
    vector<string> pdn_layers;
    vector<orientation> layers_orientation;
    list< list<string> > vias_lists;
    pdn_init_conf(pdn_layers, layers_orientation, vias_lists);

    list<pdn_tree> pdns_list;
    pdns_list = parse_pdn_block(
            pdn_block_file, 
            pdn_layers, 
            layers_orientation,
            pdn_block_output_stream
            );

    // do something on here
    
    // do something end here

    list<pdn_tree>::iterator pdn_it = pdns_list.begin();
    for(    pdn_it++;
            pdn_it != pdns_list.end();
            pdn_it++) {
        print_pdn_block_pdn_tree(
                *pdn_it, 
                pdn_layers[pdn_it->get_metal_layer()], 
                pdn_block_output_stream
                );
    }
    
    pdn_it = pdns_list.begin();
    pdn_it++;
    gen_row_block_via(
            row_block_header_file, 
            *pdn_it, 
            vias_lists.front(), 
            row_block_output_stream, 
            spice_stream,
            pdns_list.front()
            );
    
    list< list<string> >::iterator vias_list_it = vias_lists.begin();
    pdn_it = pdns_list.begin();
    list<pdn_tree>::iterator pre_pdn_it = pdn_it;
    pdn_it++;
    
    // print the upper layer of follow pins
    list<string> upper_follow_pin_name(1, vias_list_it->back());
    if(pdn_it != pdns_list.end()) {
        gen_two_layer_via(
                *pre_pdn_it, 
                *pdn_it, 
                upper_follow_pin_name, 
                pdn_block_output_stream,
                spice_stream
                );
    }

    // print the others vias
    vias_list_it++;
    for(    ;
            pdn_it != pdns_list.end()
            && vias_list_it != vias_lists.end();
            ) {
        pre_pdn_it = pdn_it;
        pdn_it++;
        if(pdn_it != pdns_list.end()) {
            gen_two_layer_via(
                    *pre_pdn_it, 
                    *pdn_it, 
                    *vias_list_it, 
                    pdn_block_output_stream,
                    spice_stream
                    );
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
