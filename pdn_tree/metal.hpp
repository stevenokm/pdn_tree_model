/**
 * define metal in pdn
 */

#ifndef METAL
#define METAL

#include <iostream>
#include <string>

using std::ostream;
using std::istream;
using std::string;

// TODO: extend to add payload
namespace pdn_model {

/**
 * define horizontal or vertical type
 */
typedef enum orientation_enum {
  horizontal,
  vertical
} orientation;

template <typename T = int>
class metal {
 public:
  metal(const int& start_x,
        const int& start_y,
        const int& end_x,
        const int& end_y,
        const unsigned& layer,
        const orientation& metal_orientation,
        const string& metal_net,
        const T& data = T());
  ~metal();

  const int start_x() const {
    return metal_start_x;
  };
  const int start_y() const {
    return metal_start_y;
  };
  const int end_x() const {
    return metal_end_x;
  };
  const int end_y() const {
    return metal_end_y;
  };
  const unsigned layer() const {
    return metal_layer;
  };
  const string net_type() const {
    return metal_net_type;
  };
  const orientation metal_orientation() const {
    return layer_orientation;
  };
  const int point_start_x() const;
  const int point_start_y() const;
  const int point_end_x() const;
  const int point_end_y() const;
  const int point_width() const;
  const int point_length() const;

  const bool operator<(const metal<T>& rhs) const;
  const bool operator==(const metal<T>& rhs) const;

  template <typename U>
  friend ostream& operator<<(ostream& out, const metal<U>& m);
  template <typename U>
  friend istream& operator>>(istream& in, metal<U>& m);

  bool shrink_extend(int left, int down, int right, int up);

  bool valid();

  const T& get_payload() const;
  T& get_payload();
  void set_payload(const T& data);

 private:
  int metal_start_x;
  int metal_start_y;
  int metal_end_x;
  int metal_end_y;
  unsigned metal_layer;
  orientation layer_orientation;
  string metal_net_type;

  T payload;
};

template <typename T = int>
ostream& operator<<(ostream& out, const metal<T>& m);
template <typename T = int>
istream& operator>>(istream& in, metal<T>& m);
}

#include "metal_impl.hpp"

#endif
