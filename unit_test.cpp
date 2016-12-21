#include "metal.hpp"
#include "pdn_tree.hpp"
#include "unit_test.hpp"

using namespace pdn_model;
using std::cout;
using std::endl;

void pdn_tree_unit_test::SetUp() {
    cout << "\t[pdn_tree_unit_test] Setup resources..." << endl;

    // insert metals
    for( int i=10; i < 100; i+=20 ) {
        test1.insert(0, i, 100, i);
    }

}

void pdn_tree_unit_test::TearDown() {
    cout << "\t[pdn_tree_unit_test] Teardown resources..." << endl;
}

TEST_F(pdn_tree_unit_test, test1_init) {

    /**
     * expect output
     *
     * METAL 0 10 100 10 0 H
     * METAL 0 30 100 30 0 H
     * METAL 0 50 100 50 0 H
     * METAL 0 70 100 70 0 H
     * METAL 0 90 100 90 0 H
     */

    pdn_tree::iterator it = test1.begin();
    EXPECT_EQ(*it, metal(0, 10, 100, 10, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(0, 30, 100, 30, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(0, 50, 100, 50, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(0, 70, 100, 70, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(0, 90, 100, 90, 0, pdn_model::horizontal)); it++;
    ASSERT_EQ(it, test1.end());

}

TEST_F(pdn_tree_unit_test, test1_insert1) {

    // insert extra metals & legalization
    for( int i=10; i < 100; i+=20 ) {
        test1.insert(100, i, 300, i);
    }

    /**
     * expect output
     *
     * METAL 0 10 100 10 0 H
     * METAL 100 10 300 10 0 H
     * METAL 0 30 100 30 0 H
     * METAL 100 30 300 30 0 H
     * METAL 0 50 100 50 0 H
     * METAL 100 50 300 50 0 H
     * METAL 0 70 100 70 0 H
     * METAL 100 70 300 70 0 H
     * METAL 0 90 100 90 0 H
     * METAL 100 90 300 90 0 H
     */

    pdn_tree::iterator it = test1.begin();
    EXPECT_EQ(*it, metal(0, 10, 100, 10, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(100, 10, 300, 10, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(0, 30, 100, 30, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(100, 30, 300, 30, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(0, 50, 100, 50, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(100, 50, 300, 50, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(0, 70, 100, 70, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(100, 70, 300, 70, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(0, 90, 100, 90, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(100, 90, 300, 90, 0, pdn_model::horizontal)); it++;
    ASSERT_EQ(it, test1.end());

}

TEST_F(pdn_tree_unit_test, test1_merge1) {

    // insert extra metals & legalization
    for( int i=10; i < 100; i+=20 ) {
        test1.insert(100, i, 300, i);
    }

    pdn_tree::iterator it;
    for( it = test1.begin();
            it != test1.end();
       ) {
        pdn_tree::iterator pre_it = it;
        it++;
        if(it == test1.end()) {
            break;
        }
        if(test1.get_horizontal_vertical() == pdn_model::vertical) {
            if(pre_it->start_x() == it->start_x() &&
                    pre_it->end_y() >= it->start_y() ) {
                it = test1.merge(pre_it, it);
            }
        } else {
            // horizontal
            if(pre_it->start_y() == it->start_y() &&
                    pre_it->end_x() >= it->start_x() ) {
                it = test1.merge(pre_it, it);
            }
        }
    }

    /**
     * expect output
     *
     * METAL 0 10 300 10 0 H
     * METAL 0 30 300 30 0 H
     * METAL 0 50 300 50 0 H
     * METAL 0 70 300 70 0 H
     * METAL 0 90 300 90 0 H
     */

    it = test1.begin();
    EXPECT_EQ(*it, metal(0, 10, 300, 10, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(0, 30, 300, 30, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(0, 50, 300, 50, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(0, 70, 300, 70, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(0, 90, 300, 90, 0, pdn_model::horizontal)); it++;
    ASSERT_EQ(it, test1.end());
}

TEST_F(pdn_tree_unit_test, test1_merge2) {

    // insert extra metals & legalization
    for( int i=10; i < 100; i+=20 ) {
        test1.insert(-100, i, 100, i);
    }

    pdn_tree::iterator it;
    for( it = test1.begin();
            it != test1.end();
       ) {
        pdn_tree::iterator pre_it = it;
        it++;
        if(it == test1.end()) {
            break;
        }
        if(test1.get_horizontal_vertical() == pdn_model::vertical) {
            if(pre_it->start_x() == it->start_x() &&
                    pre_it->end_y() >= it->start_y() ) {
                it = test1.merge(pre_it, it);
            }
        } else {
            // horizontal
            if(pre_it->start_y() == it->start_y() &&
                    pre_it->end_x() >= it->start_x() ) {
                it = test1.merge(pre_it, it);
            }
        }
    }

    /**
     * expect output
     *
     * METAL -100 10 100 10 0 H
     * METAL -100 30 100 30 0 H
     * METAL -100 50 100 50 0 H
     * METAL -100 70 100 70 0 H
     * METAL -100 90 100 90 0 H
     */

    it = test1.begin();
    EXPECT_EQ(*it, metal(-100, 10, 100, 10, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(-100, 30, 100, 30, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(-100, 50, 100, 50, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(-100, 70, 100, 70, 0, pdn_model::horizontal)); it++;
    EXPECT_EQ(*it, metal(-100, 90, 100, 90, 0, pdn_model::horizontal)); it++;
    ASSERT_EQ(it, test1.end());
}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
