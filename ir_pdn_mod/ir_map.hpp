#ifndef IR_MAP_HPP
#define IR_MAP_HPP

#include <list>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <iterator>

using std::list;
using std::ostream;
using std::istream;

class ir_map {
 public:
  class ir_map_element {
   public:
    int x;
    int y;
    double value;

    ir_map_element(int x, int y, double value);
    ir_map_element();

    friend ostream& operator<<(ostream& out,
                               const ir_map_element& ir_map_element);
    friend istream& operator>>(istream& in, ir_map_element& ir_map_element);
  };

  list<ir_map_element> ir_map_list;
  bool need_fix;

  ir_map();

  friend ostream& operator<<(ostream& out, const ir_map& ir_map);
};

#endif
