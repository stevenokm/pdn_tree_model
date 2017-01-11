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

//TODO: extend to add payload
//TODO: add center & width access api
//template<T>
namespace pdn_model {

    /**
     * define horizontal or vertical type
     */
    typedef enum orientation_enum {
        horizontal,
        vertical
    } orientation;

    class metal {
        public:
            metal(  int start_x,
                    int start_y,
                    int end_x,
                    int end_y,
                    unsigned layer,
                    orientation metal_orientation,
                    string metal_net);
            ~metal();

            const int start_x() const       { return metal_start_x; };
            const int start_y() const       { return metal_start_y; };
            const int end_x() const         { return metal_end_x; };
            const int end_y() const         { return metal_end_y; };
            const unsigned layer() const    { return metal_layer; };
            const string net_type() const   { return metal_net_type; };
            const orientation metal_orientation() const { return layer_orientation; };
            const int point_start_x() const;
            const int point_start_y() const;
            const int point_end_x() const;
            const int point_end_y() const;
            const int point_width() const;
            const int point_length() const;

            const bool operator< (const metal& rhs) const;
            const bool operator== (const metal& rhs) const;

            friend ostream& operator<< (ostream& out, const metal& m);
            friend istream& operator>> (istream& in, metal& m);

            bool shrink_extend(int left, int down, int right, int up);

            bool valid();

            // get payload
            // set payload

        private:
            int metal_start_x;
            int metal_start_y;
            int metal_end_x;
            int metal_end_y;
            unsigned metal_layer;
            orientation layer_orientation;
            string metal_net_type;

            //T payload;
    };

    ostream& operator<< (ostream& out, const metal& m);
    istream& operator>> (istream& in, metal& m);
}

#endif
