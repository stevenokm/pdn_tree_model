#include "metal.hpp"

using namespace pdn_model;
using std::endl;

template <typename T>
metal<T>::metal(const int& start_x,
                const int& start_y,
                const int& end_x,
                const int& end_y,
                const unsigned& layer,
                const orientation& metal_orientation,
                const string& metal_net,
                const T& data)
    : metal_start_x(start_x),
      metal_start_y(start_y),
      metal_end_x(end_x),
      metal_end_y(end_y),
      metal_layer(layer),
      layer_orientation(metal_orientation),
      metal_net_type(metal_net),
      payload(data) {}

template <typename T>
metal<T>::~metal() {}

template <typename T>
const bool metal<T>::operator<(const metal<T>& rhs) const {
  return (metal_start_x < rhs.metal_start_x ||
          metal_start_y < rhs.metal_start_y || metal_end_x < rhs.metal_end_x ||
          metal_end_y < rhs.metal_end_y || metal_layer < rhs.metal_layer ||
          layer_orientation < rhs.layer_orientation);
}

template <typename T>
const bool metal<T>::operator==(const metal<T>& rhs) const {
  return (metal_start_x == rhs.metal_start_x &&
          metal_start_y == rhs.metal_start_y &&
          metal_end_x == rhs.metal_end_x && metal_end_y == rhs.metal_end_y &&
          metal_layer == rhs.metal_layer &&
          layer_orientation == rhs.layer_orientation);
}

template <typename T>
ostream& pdn_model::operator<<(ostream& out, const metal<T>& m) {
  out << "METAL: (";
  out.width(10);
  out << m.metal_start_x << ", ";
  out.width(10);
  out << m.metal_start_y << ") -> (";
  out.width(10);
  out << m.metal_end_x << ", ";
  out.width(10);
  out << m.metal_end_y << ")\t";
  out << m.metal_layer << " " << m.layer_orientation << " " << m.metal_net_type
      << " ";
  out << "PAYLOAD: " << m.payload;
  return out;
}

template <typename T>
istream& pdn_model::operator>>(istream& in, metal<T>& m) {
  return in;
}

template <typename T>
bool metal<T>::shrink_extend(int left, int down, int right, int up) {
  if (metal_start_x - left > metal_end_x) {
    return false;
  }
  if (metal_start_y - down > metal_end_y) {
    return false;
  }
  if (metal_end_x + right < metal_start_x) {
    return false;
  }
  if (metal_end_y + up < metal_start_y) {
    return false;
  }

  metal_start_x -= left;
  metal_start_y -= down;
  metal_end_x += right;
  metal_end_y += up;

  return true;
}

template <typename T>
bool metal<T>::valid() {
  if (layer_orientation == pdn_model::horizontal &&
      this->point_start_y() == this->point_end_y()) {
    return true;
  }
  if (layer_orientation == pdn_model::vertical &&
      this->point_start_x() == this->point_end_x()) {
    return true;
  }

  // else
  return false;
}

template <typename T>
const int metal<T>::point_start_x() const {
  if (layer_orientation == pdn_model::horizontal) {
    return metal_start_x;
  } else if (layer_orientation == pdn_model::vertical) {
    return (metal_start_x + metal_end_x) / 2;
  } else {
    return -1;
  }
}

template <typename T>
const int metal<T>::point_start_y() const {
  if (layer_orientation == pdn_model::horizontal) {
    return (metal_start_y + metal_end_y) / 2;
  } else if (layer_orientation == pdn_model::vertical) {
    return metal_start_y;
  } else {
    return -1;
  }
}

template <typename T>
const int metal<T>::point_end_x() const {
  if (layer_orientation == pdn_model::horizontal) {
    return metal_end_x;
  } else if (layer_orientation == pdn_model::vertical) {
    return (metal_start_x + metal_end_x) / 2;
  } else {
    return -1;
  }
}

template <typename T>
const int metal<T>::point_end_y() const {
  if (layer_orientation == pdn_model::horizontal) {
    return (metal_start_y + metal_end_y) / 2;
  } else if (layer_orientation == pdn_model::vertical) {
    return metal_end_y;
  } else {
    return -1;
  }
}

template <typename T>
const int metal<T>::point_width() const {
  if (layer_orientation == pdn_model::horizontal) {
    return metal_end_y - metal_start_y;
  } else if (layer_orientation == pdn_model::vertical) {
    return metal_end_x - metal_start_x;
  } else {
    return -1;
  }
}

template <typename T>
const int metal<T>::point_length() const {
  if (layer_orientation == pdn_model::horizontal) {
    return metal_end_x - metal_start_x;
  } else if (layer_orientation == pdn_model::vertical) {
    return metal_end_y - metal_start_y;
  } else {
    return -1;
  }
}

template <typename T>
const T& metal<T>::get_payload() const {
  return payload;
}

template <typename T>
T& metal<T>::get_payload() {
  return payload;
}

template <typename T>
void metal<T>::set_payload(const T& data) {
  payload = data;
}
