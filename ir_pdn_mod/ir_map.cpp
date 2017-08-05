#include "ir_map.hpp"

using std::endl;

ostream& operator<<(ostream& out,
                    const ir_map::ir_map_element& ir_map_element) {
  out << std::fixed;
  std::streamsize ss = out.precision();
  return out << endl << "# " << ir_map_element.x << " " << ir_map_element.y
             << " " << std::setprecision(9) << ir_map_element.value
             << std::setprecision(ss);
}

istream& operator>>(istream& in, ir_map::ir_map_element& ir_map_element) {
  char buf[256];
  in.getline(buf, 256, '_');
  ir_map_element.x = atoi(buf);
  in.getline(buf, 256, ',');
  ir_map_element.y = atoi(buf);
  in.getline(buf, 256);
  ir_map_element.value = atof(buf);
  return in;
}

ostream& operator<<(ostream& out, const ir_map& ir_map_table) {
  // std::copy(std::begin(ir_map.ir_map_list),
  // std::end(ir_map.ir_map_list),std::ostream_iterator<ir_map::ir_map_element>(out,
  // " "));
  for (list<ir_map::ir_map_element>::const_iterator ir_map_it =
           ir_map_table.ir_map_list.begin();
       ir_map_it != ir_map_table.ir_map_list.end();
       ir_map_it++) {
    out << *ir_map_it << " ";
  }
  out << (ir_map_table.need_fix ? "True" : "False");
  return out;
}

ir_map::ir_map_element::ir_map_element(int x, int y, double value)
    : x(x), y(y), value(value) {}

ir_map::ir_map_element::ir_map_element() {}

ir_map::ir_map() : need_fix(false) {}
