/**
 * define metal in pdn
 */

#ifndef METAL
#define METAL

#include <iostream>

using std::ostream;
using std::istream;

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
                    orientation metal_orientation);
            ~metal();

            const int start_x() const       { return metal_start_x; };
            const int start_y() const       { return metal_start_y; };
            const int end_x() const         { return metal_end_x; };
            const int end_y() const         { return metal_end_y; };
            const unsigned layer() const    { return metal_layer; };

            const bool operator< (const metal& rhs) const;
            const bool operator== (const metal& rhs) const;

            friend ostream& operator<< (ostream& out, const metal& m);
            friend istream& operator>> (istream& in, metal& m);

            bool shrink_extend(int left, int down, int right, int up);

            bool valid();

        private:
            int metal_start_x;
            int metal_start_y;
            int metal_end_x;
            int metal_end_y;
            unsigned metal_layer;
            orientation layer_orientation;
    };

    ostream& operator<< (ostream& out, const metal& m);
    istream& operator>> (istream& in, metal& m);
}

#endif
