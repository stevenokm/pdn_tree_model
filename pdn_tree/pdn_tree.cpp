
#include <stdexcept>
#include <sstream>
#include <string>

#include "pdn_tree.hpp"

using namespace pdn_model;
using std::invalid_argument;
using std::string;
using std::stringstream;
using std::cerr;
using std::endl;

// pdn_tree::iterator

pdn_tree::iterator::iterator()
: first_tree(NULL) {
}

pdn_tree::iterator::iterator(first_index_tree_it orig_first_it, second_index_tree_it orig_second_it, first_index_tree* orig_first_tree)
:   first_it(orig_first_it),
    second_it(orig_second_it),
    first_tree(orig_first_tree) {
}

pdn_tree::iterator::iterator(const iterator& orig)
:   first_it(orig.first_it),
    second_it(orig.second_it),
    first_tree(orig.first_tree) {

}

pdn_tree::iterator::~iterator() {

}

pdn_tree::iterator& pdn_tree::iterator::operator=(const iterator& orig) {
    first_it = orig.first_it;
    second_it = orig.second_it;
    first_tree = orig.first_tree;
    return *this;
}
bool pdn_tree::iterator::operator==(const iterator& rhs) const {
    return (first_it == rhs.first_it &&
            second_it == rhs.second_it &&
            (*first_tree) == (*rhs.first_tree));
}
bool pdn_tree::iterator::operator!=(const iterator& rhs) const {
    return ! (this->operator==(rhs));
}

pdn_tree::iterator& pdn_tree::iterator::operator++() {
   second_it++; // force increase 2nd iterator
   if(second_it == first_it->second.end()) { // if is last element in 2nd tree
       first_it++; // find next 2nd tree
       if(first_it != first_tree->end()) { // if is not last 2nd tree
           // change to next 2nd tree's 1st element
           second_it = first_it->second.begin();
       }
       // else is last 2nd tree, keep last element in 2nd tree,
       // throw exception in next increment
   }
   return *this;
}
pdn_tree::iterator& pdn_tree::iterator::operator++(int rhs) {
    return this->operator++();
}
pdn_tree::iterator& pdn_tree::iterator::operator--() {
   if(second_it == first_it->second.begin()) { // if is first element in 2nd tree
       first_it--; // find previous 2nd tree
       if(first_it != first_tree->begin()) { // if is not first 2nd tree
           // change to next 2nd tree's 1st element
           second_it = first_it->second.end();
           second_it--;
       }
       // else is first 2nd tree, keep first element in 2nd tree,
       // throw exception in next increment
   } else { // else decrease 2nd iterator
       second_it--;
   }
   return *this;
}
pdn_tree::iterator& pdn_tree::iterator::operator--(int rhs) {
    return this->operator--();
}

pdn_tree::iterator::reference pdn_tree::iterator::operator*() const {
    return second_it->second;
}
pdn_tree::iterator::pointer pdn_tree::iterator::operator->() const {
    return &(second_it->second);
}

// pdn_tree::const_iterator

pdn_tree::const_iterator::const_iterator ()
: first_tree(NULL) {
}

pdn_tree::const_iterator::const_iterator(first_index_tree_cit orig_first_it, second_index_tree_cit orig_second_it, const first_index_tree* orig_first_tree)
:   first_it(orig_first_it),
    second_it(orig_second_it),
    first_tree(orig_first_tree) {
}
pdn_tree::const_iterator::const_iterator (const const_iterator& orig)
:   first_it(orig.first_it),
    second_it(orig.second_it),
    first_tree(orig.first_tree) {
}
pdn_tree::const_iterator::const_iterator (const iterator& orig)
:   first_it(orig.first_it),
    second_it(orig.second_it),
    first_tree(orig.first_tree) {
}
pdn_tree::const_iterator::~const_iterator() {
}

typename pdn_tree::const_iterator::const_iterator& pdn_tree::const_iterator::operator=(const const_iterator& orig) {
    first_it = orig.first_it;
    second_it = orig.second_it;
    first_tree = orig.first_tree;
    return *this;
}
bool pdn_tree::const_iterator::operator==(const const_iterator& rhs) const {
    return (first_it == rhs.first_it &&
            second_it == rhs.second_it &&
            (*first_tree) == (*rhs.first_tree));
}
bool pdn_tree::const_iterator::operator!=(const const_iterator& rhs) const {
    return ! (this->operator==(rhs));
}

typename pdn_tree::const_iterator::const_iterator& pdn_tree::const_iterator::operator++() {
   second_it++; // force increase 2nd iterator
   if(second_it == first_it->second.end()) { // if is last element in 2nd tree
       first_it++; // find next 2nd tree
       if(first_it != first_tree->end()) { // if is not last 2nd tree
           // change to next 2nd tree's 1st element
           second_it = first_it->second.begin();
       }
       // else is last 2nd tree, keep last element in 2nd tree,
       // throw exception in next increment
   }
   return *this;
}
typename pdn_tree::const_iterator::const_iterator& pdn_tree::const_iterator::operator++(int rhs) {
    return this->operator++();
}
typename pdn_tree::const_iterator::const_iterator& pdn_tree::const_iterator::operator--() {
   if(second_it == first_it->second.begin()) { // if is first element in 2nd tree
       first_it--; // find previous 2nd tree
       if(first_it != first_tree->begin()) { // if is not first 2nd tree
           // change to next 2nd tree's 1st element
           second_it = first_it->second.end();
           second_it--;
       }
       // else is first 2nd tree, keep first element in 2nd tree,
       // throw exception in next increment
   } else { // else decrease 2nd iterator
       second_it--;
   }
   return *this;
}
typename pdn_tree::const_iterator::const_iterator& pdn_tree::const_iterator::operator--(int rhs) {
    return this->operator--();
}

pdn_tree::const_iterator::const_reference pdn_tree::const_iterator::operator*() const {
    return second_it->second;
}
pdn_tree::const_iterator::const_pointer pdn_tree::const_iterator::operator->() const {
    return &(second_it->second);
}

// pdn_tree

pdn_tree::pdn_tree(unsigned layer, orientation metal_orientation)
:   metal_layer(layer),
    layer_orientation(metal_orientation) {
}

/**
 * class destructor
 */
pdn_tree::~pdn_tree() {
}

/**
 * insert metal into model
 */
pdn_tree::iterator pdn_tree::insert(const metal& source_metal) {
    first_index_tree_ret ret_1;
    second_index_tree_ret ret_2;
    if(layer_orientation == pdn_model::vertical) {
        ret_1 = metal_first_index_tree.insert(
                first_index_tree_element(source_metal.point_start_x(), second_index_tree())
                );
        ret_2 = ret_1.first->second.insert(
                second_index_tree_element(source_metal.point_start_y(), metal(source_metal))
                );
        //TODO: merge if collision
    } else if (layer_orientation == pdn_model::horizontal) {
        ret_1 = metal_first_index_tree.insert(
                first_index_tree_element(source_metal.point_start_y(), second_index_tree())
                );
        ret_2 = ret_1.first->second.insert(
                second_index_tree_element(source_metal.point_start_x(), metal(source_metal))
                );
    }
    return pdn_tree::iterator(ret_1.first, ret_2.first, &metal_first_index_tree);
}
pdn_tree::iterator pdn_tree::insert(int start_x, int start_y, int end_x, int end_y, string net_type) {
    return this->insert(
            metal(start_x,
                start_y,
                end_x,
                end_y,
                metal_layer,
                layer_orientation,
                net_type
                )
            );
}

/**
 * remove metal from model
 */
bool pdn_tree::erase(pdn_tree::iterator& target) {
    if(target.first_tree != &metal_first_index_tree ||
            target.first_it == metal_first_index_tree.end() ||
            target.second_it == target.first_it->second.end()) {
        return false;
    }
    target.first_it->second.erase(target.second_it);
    return true;
}

/**
 * split metal into 2 parts
 */
std::pair<pdn_tree::iterator, pdn_tree::iterator> pdn_tree::split(pdn_tree::iterator& target, int second_index) {

    typedef std::pair<pdn_tree::iterator, pdn_tree::iterator> iterator_pair;

    pdn_tree::iterator res;

    //TODO: verify target
    if( layer_orientation == pdn_model::vertical ) {
        if( second_index <= target->start_y() ||
                second_index >= target->end_y() ) {
            return iterator_pair(target, this->end());
        }
        res = this->insert(target->start_x(), second_index, target->end_x(), target->end_y(), target->net_type());
        target->shrink_extend(0, 0, 0, second_index - target->end_y());
    } else {
        if( second_index <= target->start_x() ||
                second_index >= target->end_x() ) {
            return iterator_pair(target, this->end());
        }
        res = this->insert(second_index, target->start_y(), target->end_x(), target->end_y(), target->net_type());
        target->shrink_extend(0, 0, second_index - target->end_x(), 0);
    }
    return iterator_pair(target, res);
}

/**
 * merge 2 metals into 1
 */
pdn_tree::iterator pdn_tree::merge(pdn_tree::iterator& source, pdn_tree::iterator& target) {
    //TODO: source inside target (or the oppisite)
    if(layer_orientation == pdn_model::vertical) {
        if(source->point_start_x() == target->point_start_x()) {
            if(source->point_end_y() >= target->point_start_y() &&
                    source->point_start_y() < target->point_end_y()) {
                source->shrink_extend(
                        0,
                        0,
                        0,
                        target->point_end_y() - source->point_end_y()
                        );
                this->erase(target);
                return source;
            } else if(source->point_start_y() <= target->point_end_y() &&
                    source->point_end_y() > target->point_start_y()) {
                target->shrink_extend(
                        0,
                        0,
                        0,
                        source->point_end_y() - target->point_end_y()
                        );
                this->erase(source);
                return target;
            } else {
                return this->end();
            }
        } else {
            return this->end();
        }
    } else {
        // horizontal
        if(source->point_start_y() == target->point_start_y()) {
            if(source->point_end_x() >= target->point_start_x() &&
                    source->point_start_x() < target->point_end_x()) {
                source->shrink_extend(
                        0,
                        0,
                        target->point_end_x() - source->point_end_x(),
                        0
                        );
                this->erase(target);
                return source;
            } else if(source->point_start_x() <= target->point_end_x() &&
                    source->point_end_x() > target->point_start_x()) {
                target->shrink_extend(
                        0,
                        0,
                        source->point_end_x() - target->point_end_x(),
                        0
                        );
                this->erase(source);
                return target;
            } else {
                return this->end();
            }
        } else {
            return this->end();
        }
    }
}

/**
 * model legalization
 */
bool pdn_tree::legalization() {
    if(this->get_horizontal_vertical() != pdn_model::vertical &&
            this->get_horizontal_vertical() != pdn_model::horizontal) {
        cerr << "Invalid direction " << this->get_horizontal_vertical() << endl;
        return false;
    }
    pdn_tree::iterator it, res;
    for( it = this->begin();
            it != this->end();
            it++
       ) {
        if(!it->valid() ||
                it->metal_orientation() != this->get_horizontal_vertical() ||
                it->layer() != this->get_metal_layer()) {
            cerr << "Invalid metal: " << *it << endl;
            return false;
        }
        if(this->get_horizontal_vertical() == pdn_model::vertical &&
                (it.first_it->first != it->point_start_x() ||
                 it.second_it->first != it->point_start_y())) {
            res = this->insert(
                    it->start_x(),
                    it->start_y(),
                    it->end_x(),
                    it->end_y(),
                    it->net_type()
                    );
            this->erase(it);
            it = res;
        } else if(this->get_horizontal_vertical() == pdn_model::horizontal &&
                (it.first_it->first != it->point_start_y() ||
                 it.second_it->first != it->point_start_x())) {
            res = this->insert(
                    it->start_x(),
                    it->start_y(),
                    it->end_x(),
                    it->end_y(),
                    it->net_type()
                    );
            this->erase(it);
            it = res;
        }
    }
    for( it = this->begin();
            it != this->end();
       ) {
        pdn_tree::iterator pre_it = it;
        it++;
        if(it == this->end()) {
            break;
        }
        res = this->merge(pre_it, it);
        if(res != this->end()) {
            it = res;
        }
    }
    return true;
}

/**
 * set layer orientation
 */
void pdn_tree::set_horizontal_vertical(orientation metal_orientation) {
    if( metal_orientation == pdn_model::vertical ||
        metal_orientation == pdn_model::horizontal) {
        layer_orientation = metal_orientation;
    } else {
        stringstream ss;
        ss << metal_orientation;
        throw invalid_argument(ss.str());
    }
}

/**
 * get layer orientation
 */
const orientation pdn_tree::get_horizontal_vertical() const {
    return layer_orientation;
}

/**
 * set layer number
 */
void pdn_tree::set_metal_layer(unsigned layer) {
    metal_layer = layer;
}

/**
 * get layer orientation
 */
const unsigned pdn_tree::get_metal_layer() const {
    return metal_layer;
}
/**
 * access functions
 */
pdn_tree::iterator pdn_tree::begin() {
    first_index_tree_it it_1 = metal_first_index_tree.begin();
    second_index_tree_it it_2 = it_1->second.begin();
    return iterator(it_1, it_2, &metal_first_index_tree);
}
pdn_tree::const_iterator pdn_tree::begin() const {
    first_index_tree_cit it_1 = metal_first_index_tree.begin();
    second_index_tree_cit it_2 = it_1->second.begin();
    return const_iterator(it_1, it_2, &metal_first_index_tree);
}
pdn_tree::iterator pdn_tree::end() {
    first_index_tree_it it_1 = metal_first_index_tree.end();
    it_1--;
    second_index_tree_it it_2 = it_1->second.end();
    return iterator(metal_first_index_tree.end(), it_2, &metal_first_index_tree);
}
pdn_tree::const_iterator pdn_tree::end() const {
    first_index_tree_cit it_1 = metal_first_index_tree.end();
    it_1--;
    second_index_tree_cit it_2 = it_1->second.end();
    return const_iterator(metal_first_index_tree.end(), it_2, &metal_first_index_tree);
}

/**
 * find functions
 */
pdn_tree::iterator pdn_tree::find(int first_index) {
    first_index_tree_it res = this->find_tree(first_index);
    if(res == metal_first_index_tree.end()) {
        return this->end();
    } else {
        return pdn_tree::iterator(res, res->second.begin(), &metal_first_index_tree);
    }
}
pdn_tree::iterator pdn_tree::upper_bound(int first_index) {
    first_index_tree_it res = this->upper_bound_tree(first_index);
    if(res == metal_first_index_tree.end()) {
        return this->end();
    } else {
        return pdn_tree::iterator(res, res->second.begin(), &metal_first_index_tree);
    }
}
pdn_tree::iterator pdn_tree::lower_bound(int first_index) {
    first_index_tree_it res = this->lower_bound_tree(first_index);
    if(res == metal_first_index_tree.end()) {
        return this->end();
    } else {
        return pdn_tree::iterator(res, res->second.begin(), &metal_first_index_tree);
    }
}
pdn_tree::first_index_tree_it pdn_tree::find_tree(int first_index) {
    return metal_first_index_tree.find(first_index);
}
pdn_tree::first_index_tree_it pdn_tree::upper_bound_tree(int first_index) {
    return metal_first_index_tree.upper_bound(first_index);
}
pdn_tree::first_index_tree_it pdn_tree::lower_bound_tree(int first_index) {
    return metal_first_index_tree.lower_bound(first_index);
}

ostream& pdn_model::operator<< (ostream& out, const pdn_tree& pdn) {
    //TODO
    return out;
}
istream& pdn_model::operator>> (istream& in, pdn_tree& pdn) {
    //TODO
    return in;
}

