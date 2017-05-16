#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <list>

#include <boost/program_options/options_description.hpp>
#include <boost/program_options/variables_map.hpp>
#include <boost/program_options/parsers.hpp>

#include "pdn_tree.hpp"

using std::cout;
using std::cerr;
using std::endl;
using std::string;
using std::fstream;
using std::ostream;
using std::stringstream;
using std::getline;
using std::list;

using pdn_model::pdn_tree;

namespace po = boost::program_options;

const int sample_x_stepping = 100;
const int sample_start_time = 150; // ps
const int sample_end_time = 250; // ps

void print_stack_vias(
        int x,
        int y,
        list<string>& via_list,
        ostream& sample_spice_file
        )
{
    for(list<string>::iterator it = via_list.begin();
            it != via_list.end();
            it++) {
        cout << ".via " << (float) x / 1000 << " "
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
        fstream& row_block_header_file,
        pdn_tree last_layer_PDN,
        list<string>& via_list,
        ostream& sample_spice_file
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
        cout << "# ";
        if(token == ".row_block") {
            file_line >> temp_float;
            row_block_llx = temp_float * 1000;
            file_line >> temp_float;
            row_block_lly = temp_float * 1000;
            file_line >> temp_float;
            row_block_urx = temp_float * 1000;
            file_line >> temp_float;
            row_block_ury = temp_float * 1000;
            cout << "row block ((" << row_block_llx << " " << row_block_lly << ") "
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
            cout << "pg pattern: " << pg_pattern;

            if(state == 1) {
                state = 2;
            } else {
                state = 0;
            }
        } else {
            cout << token;
            state = 0;
        }

        file_line >> token;
        while(!file_line.eof()) {
            cout << token;
            file_line >> token;
        }
        cout << endl;

        cout << line << endl;

        if(state == 2) {
            //TODO: the upper row's sample points are not output
            int row_block_mid_y = (row_block_lly + row_block_ury) / 2;
            int x_stepping = sample_x_stepping;
            int current_x = row_block_llx + x_stepping;
            list<string> sample_via(1, via_list.front());
            stringstream temp_ss;

            cout.precision(3);
            cout << std::fixed;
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
                                sample_spice_file
                                );
                        print_stack_vias(
                                current_x,
                                row_block_mid_y,
                                sample_via,
                                sample_spice_file
                                );
                        print_stack_vias(
                                current_x,
                                row_block_ury,
                                sample_via,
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
                                        sample_spice_file
                                        );
                                print_stack_vias(
                                        it->point_start_x(),
                                        row_block_ury,
                                        via_list,
                                        temp_ss // drop upper sample point
                                        );
                                break;
                            case 1:
                                print_stack_vias(
                                        it->point_start_x(),
                                        row_block_mid_y,
                                        via_list,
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
                                        sample_spice_file
                                        );
                                break;
                            case 1:
                                print_stack_vias(
                                        it->point_start_x(),
                                        row_block_lly,
                                        via_list,
                                        sample_spice_file
                                        );
                                print_stack_vias(
                                        it->point_start_x(),
                                        row_block_ury,
                                        via_list,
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
                print_stack_vias(current_x, row_block_lly, sample_via, sample_spice_file);
                print_stack_vias(current_x, row_block_mid_y, sample_via, sample_spice_file);
                print_stack_vias(current_x, row_block_ury, sample_via, temp_ss); // drop upper sample point
            }
        }
    }
}

int main(int argc, char** argv) {

    fstream row_block_header_file;
    fstream row_block_spice_file;
    bool use_cout = false;

    // Declare the supported options.
    po::options_description desc("Allowed options");
    desc.add_options()
        ("help", "produce help message")
        ("header", po::value<string>(), "set header file path")
        ("output", po::value<string>(), "set output file path")
        ("spice", po::value<string>(), "set spice file path")
        ;

    po::variables_map vm;
    po::store(po::parse_command_line(argc, argv, desc), vm);
    po::notify(vm);

    if (vm.count("help")) {
        cout << desc << "\n";
        return 1;
    }

    if (vm.count("header")) {
        cout << "# Header file path is "
            << vm["header"].as<string>() << endl;
        row_block_header_file.open(
                vm["header"].as<string>().c_str(), fstream::in
                );
        if(!row_block_header_file.is_open()){
            cerr << "Cannot open file " << vm["header"].as<string>() << endl;
            return 1;
        }

    } else {
        cout << "# Header file path is not set.\n";
        return 0;
    }
    if (vm.count("spice")) {
        row_block_spice_file.open(vm["spice"].as<string>().c_str(), fstream::out);
        if(!row_block_spice_file.is_open()){
            cerr << "Cannot open file " << vm["spice"].as<string>().c_str() << ". Redirect to stdout." << endl;
            use_cout = true;
        }
    } else {
        use_cout = true;
    }

    pdn_tree M6(6, pdn_model::vertical);
    //.metal 1669.000 1694.304 1670.000 1905.423 M6
    //.metal 1676.000 1694.304 1677.000 1905.423 M6
    //.metal 1708.000 1694.304 1709.000 1905.423 M6
    //.metal 1713.000 1694.304 1714.000 1905.423 M6
    //.metal 1740.000 1694.304 1741.000 1905.423 M6
    //.metal 1757.000 1694.304 1758.000 1905.423 M6
    //.metal 1772.000 1694.304 1773.000 1905.423 M6
    //.metal 1801.000 1694.304 1802.000 1905.423 M6
    //.metal 1804.000 1694.304 1805.000 1905.423 M6
    //.metal 1836.000 1694.304 1837.000 1905.423 M6
    //.metal 1845.000 1694.304 1846.000 1905.423 M6
    //.metal 1868.000 1694.304 1869.000 1905.423 M6
    //.metal 1889.000 1694.304 1890.000 1905.423 M6
    //.metal 1900.000 1694.304 1901.000 1905.423 M6
    //.metal 1932.000 1694.304 1933.000 1905.423 M6
    //.metal 1964.000 1694.304 1965.000 1905.423 M6
    //.metal 1977.000 1694.304 1978.000 1905.423 M6
    //.metal 1996.000 1694.304 1997.000 1905.423 M6
    //.metal 2021.000 1694.304 2022.000 1905.423 M6
    //.metal 2028.000 1694.304 2029.000 1905.423 M6
    //.metal 2060.000 1694.304 2061.000 1905.423 M6
    //.metal 2065.000 1694.304 2066.000 1905.423 M6
    //.metal 2092.000 1694.304 2093.000 1905.423 M6
    //.metal 2109.000 1694.304 2110.000 1905.423 M6
    //.metal 2124.000 1694.304 2125.000 1905.423 M6
    //.metal 2153.000 1694.304 2154.000 1905.423 M6
    //.metal 2156.000 1694.304 2157.000 1905.423 M6
    M6.insert(1669000, 1694304, 1670000, 1905423, string("Ground"));
    M6.insert(1676000, 1694304, 1677000, 1905423, string("Power"));
    //M6.insert(1708000, 1694304, 1709000, 1905423, string("Power"));
    M6.insert(1713000, 1694304, 1714000, 1905423, string("Ground"));
    M6.insert(1740000, 1694304, 1741000, 1905423, string("Power"));
    //M6.insert(1757000, 1694304, 1758000, 1905423, string("Ground"));
    //M6.insert(1772000, 1694304, 1773000, 1905423, string("Power"));
    M6.insert(1801000, 1694304, 1802000, 1905423, string("Ground"));
    M6.insert(1804000, 1694304, 1805000, 1905423, string("Power"));
    //M6.insert(1836000, 1694304, 1837000, 1905423, string("Power"));
    //M6.insert(1845000, 1694304, 1846000, 1905423, string("Ground"));

    M6.insert(1868000, 1694304, 1869000, 1905423, string("Power"));
    M6.insert(1889000, 1694304, 1890000, 1905423, string("Ground"));
    //M6.insert(1900000, 1694304, 1901000, 1905423, string("Power"));
    M6.insert(1932000, 1694304, 1933000, 1905423, string("Power"));
    //M6.insert(1964000, 1694304, 1965000, 1905423, string("Power"));
    M6.insert(1977000, 1694304, 1978000, 1905423, string("Ground"));
    M6.insert(1996000, 1694304, 1997000, 1905423, string("Power"));
    //M6.insert(2021000, 1694304, 2022000, 1905423, string("Ground"));
    //M6.insert(2028000, 1694304, 2029000, 1905423, string("Power"));
    M6.insert(2060000, 1694304, 2061000, 1905423, string("Power"));
    M6.insert(2065000, 1694304, 2066000, 1905423, string("Ground"));
    //M6.insert(2092000, 1694304, 2093000, 1905423, string("Power"));
    //M6.insert(2109000, 1694304, 2110000, 1905423, string("Ground"));
    M6.insert(2124000, 1694304, 2125000, 1905423, string("Power"));
    M6.insert(2153000, 1694304, 2154000, 1905423, string("Ground"));
    M6.insert(2156000, 1694304, 2157000, 1905423, string("Power"));

    list<string> via_list;
    via_list.push_back(string("VIA1"));
    via_list.push_back(string("VIA2"));
    via_list.push_back(string("VIA3"));
    via_list.push_back(string("VIA4"));
    via_list.push_back(string("VIA5"));

    if (use_cout) {
        gen_row_block_via(row_block_header_file, M6, via_list, cout);
    } else {
        gen_row_block_via(row_block_header_file, M6, via_list, row_block_spice_file);
    }
    row_block_header_file.close();
    row_block_spice_file.close();

    return 0;
}
