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
	class pdn_tree {
		public:

            /**
             * define second-level binary tree
             */
            typedef std::map<int, class metal> second_index_tree;

            /**
             * define first-level binary tree
             */
            typedef std::map<int, second_index_tree> first_index_tree;

            /**
             * define top-to-first-level iterator
             */
            typedef first_index_tree::iterator first_index_tree_it;
            typedef first_index_tree::const_iterator first_index_tree_cit;

            /**
             * define first-to-second-level iterator
             */
            typedef second_index_tree::iterator second_index_tree_it;
            typedef second_index_tree::const_iterator second_index_tree_cit;

			class iterator { 
				public:
					typedef metal& reference;
					typedef metal* pointer;

					iterator();
					iterator(const iterator&);
					~iterator();

					iterator& operator=(const iterator&);
					bool operator==(const iterator&) const;
					bool operator!=(const iterator&) const;

					iterator& operator++();
					iterator& operator++(int);
					iterator& operator--();
					iterator& operator--(int);

					reference operator*() const;
					pointer operator->() const;
                
                private:
                    first_index_tree_it first_it;
                    second_index_tree_it second_it;
			};
			class const_iterator {
				public:
					typedef metal& const_reference;
					typedef metal* const_pointer;

					const_iterator ();
					const_iterator (const const_iterator&);
					const_iterator (const iterator&);
					~const_iterator();

					const_iterator& operator=(const const_iterator&);
					bool operator==(const const_iterator&) const;
					bool operator!=(const const_iterator&) const;

					const_iterator& operator++();
					const_iterator& operator--();

					const_reference operator*() const;
					const_pointer operator->() const;
                private:
                    first_index_tree_cit first_it;
                    second_index_tree_cit second_it;
			};

			/**
			 * class constructor
			 */
			pdn_tree(unsigned, orientation);

			/**
			 * class destructor
			 */
			~pdn_tree();

			/**
			 * insert metal into model
			 */
			iterator insert(metal); 
			iterator insert(int, int, int, int);

			/**
			 * remove metal from model
			 */
			bool erase(iterator);

			/**
			 * seprate metal into 2 parts
			 */
			std::pair<iterator, iterator> seprate(iterator, int);

			/**
			 * merge 2 metals into 1 
			 */
			iterator merge(iterator, iterator);

			/**
			 * model legalization
			 */
			const bool legalization();

			/** 
			 * set layer orientation
			 */
			void set_horizontal_vertical(orientation);

			/** 
			 * get layer orientation
			 */
			const orientation get_horizontal_vertical() const;

			/** 
			 * set layer number
			 */
			void set_metal_layer(unsigned);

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
            iterator find(int);
            iterator upper_bound(int);
            iterator lower_bound(int);
            first_index_tree_it find_tree(int);
            first_index_tree_it upper_bound_tree(int);
            first_index_tree_it lower_bound_tree(int);

            friend ostream& operator << (ostream& out, const pdn_tree& m);
            friend istream& operator >> (istream& in, pdn_tree& m);

		private:

			/**
			 * layer orientation
			 */
			orientation    layer_orientation;

            /**
             * layer number
             */
            unsigned        metal_layer;

			/**
			 * first index tree
			 */
			first_index_tree    metal_first_index_tree;
	};

}

#endif
