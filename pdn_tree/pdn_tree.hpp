/**
 * define PDN model, two-level binary tree
 */

#ifndef PDN_TREE
#define PDN_TREE

#include <map>
#include <istream>

#include "metal.hpp"

using std::map;
using std::ostream;
using std::istream;

namespace pdn_model {
/**
 * pdn tree class
 */

template <typename T = int>
class pdn_tree {
 public:
  /**
   * define second-level binary tree
   */
  typedef typename std::map<int, class metal<T> > second_index_tree;

  /**
   * define first-level binary tree
   */
  typedef typename std::map<int, second_index_tree> first_index_tree;

  /**
   * define second-level tree element
   */
  typedef typename std::pair<int, class metal<T> > second_index_tree_element;

  /**
   * define first-level tree element
   */
  typedef typename std::pair<int, second_index_tree> first_index_tree_element;

  /**
   * define top-to-first-level iterator
   */
  typedef typename first_index_tree::iterator first_index_tree_it;
  typedef typename first_index_tree::const_iterator first_index_tree_cit;

  /**
   * define first-to-second-level iterator
   */
  typedef typename second_index_tree::iterator second_index_tree_it;
  typedef typename second_index_tree::const_iterator second_index_tree_cit;

  /**
   * define second-level find result
   */
  typedef typename std::pair<second_index_tree_it, bool> second_index_tree_ret;

  /**
   * define first-level find result
   */
  typedef typename std::pair<first_index_tree_it, bool> first_index_tree_ret;

  class iterator;
  class const_iterator {
    friend class pdn_tree<T>;

   public:
    typedef const metal<T>& const_reference;
    typedef const metal<T>* const_pointer;

    const_iterator();
    const_iterator(first_index_tree_cit orig_first_it,
                   second_index_tree_cit orig_second_it,
                   const first_index_tree* orig_first_tree);
    const_iterator(const const_iterator& orig);
    const_iterator(const iterator& orig);
    ~const_iterator();

    const_iterator& operator=(const const_iterator& orig);
    bool operator==(const const_iterator& rhs) const;
    bool operator!=(const const_iterator& rhs) const;

    const_iterator& operator++();
    const_iterator& operator++(int rhs);
    const_iterator& operator--();
    const_iterator& operator--(int rhs);

    const_reference operator*() const;
    const_pointer operator->() const;

   private:
    first_index_tree_cit first_it;
    second_index_tree_cit second_it;
    const first_index_tree* first_tree;
  };
  class iterator {
    friend class pdn_tree<T>;
    friend class const_interator;

   public:
    typedef metal<T>& reference;
    typedef metal<T>* pointer;

    iterator();
    iterator(first_index_tree_it orig_first_it,
             second_index_tree_it orig_second_it,
             first_index_tree* orig_first_tree);
    iterator(const iterator& orig);
    ~iterator();

    iterator& operator=(const iterator& orig);
    bool operator==(const iterator& rhs) const;
    bool operator!=(const iterator& rhs) const;

    iterator& operator++();
    iterator& operator++(int rhs);
    iterator& operator--();
    iterator& operator--(int rhs);

    reference operator*() const;
    pointer operator->() const;

    // friend const_iterator::const_iterator(const iterator& orig);
   private:
    first_index_tree_it first_it;
    second_index_tree_it second_it;
    first_index_tree* first_tree;
  };

  /**
   * class constructor
   */
  pdn_tree(unsigned layer, orientation metal_orientation);

  /**
   * class destructor
   */
  ~pdn_tree();

  /**
   * insert metal into model
   */
  iterator insert(const metal<T>& source_metal);
  iterator insert(int start_x,
                  int start_y,
                  int end_x,
                  int end_y,
                  string net_type,
                  const T& data = T());

  /**
   * remove metal from model
   */
  bool erase(iterator& target);

  /**
   * split metal into 2 parts
   */
  std::pair<iterator, iterator> split(iterator& target, int second_index);

  /**
   * merge 2 metals into 1
   */
  iterator merge(iterator& source, iterator& target);

  /**
   * model legalization
   */
  bool legalization();

  /**
   * set layer orientation
   */
  void set_horizontal_vertical(orientation metal_orientation);

  /**
   * get layer orientation
   */
  const orientation get_horizontal_vertical() const;

  /**
   * set layer number
   */
  void set_metal_layer(unsigned layer);

  /**
   * get layer orientation
   */
  const unsigned get_metal_layer() const;
  /**
   * access functions
   */
  iterator begin();
  const_iterator begin() const;
  const_iterator cbegin() const;
  iterator end();
  const_iterator end() const;
  const_iterator cend() const;

  /**
   * find functions
   */
  iterator find(int first_index);
  iterator upper_bound(int first_index);
  iterator lower_bound(int first_index);
  first_index_tree_it find_tree(int first_index);
  first_index_tree_it upper_bound_tree(int first_index);
  first_index_tree_it lower_bound_tree(int first_index);
  first_index_tree_it first_tree_end() { return metal_first_index_tree.end(); }
  first_index_tree_it first_tree_begin() {
    return metal_first_index_tree.begin();
  }

  long long unsigned metal_area();

  template <typename U>
  friend ostream& operator<<(ostream& out, const pdn_tree<U>& pdn);
  template <typename U>
  friend istream& operator>>(istream& in, pdn_tree<U>& pdn);

 private:
  /**
   * layer orientation
   */
  orientation layer_orientation;

  /**
   * layer number
   */
  unsigned metal_layer;

  /**
   * first index tree
   */
  first_index_tree metal_first_index_tree;
};

template <typename T = int>
ostream& operator<<(ostream& out, const pdn_tree<T>& pdn);
template <typename T = int>
istream& operator>>(istream& in, pdn_tree<T>& pdn);
}

#include "pdn_tree_impl.hpp"

#endif
