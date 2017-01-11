#ifndef UNIT_TEST
#define UNIT_TEST

#include "gtest/gtest.h"
#include "pdn_tree.hpp"

using namespace pdn_model;
using std::cout;
using std::endl;

class pdn_tree_unit_test : public ::testing::Test {
    protected:
        pdn_tree_unit_test()
            : test1(0, pdn_model::horizontal)
        {
            // You can do set-up work for each test here.
            cout << "\t[pdn_tree_unit_test] Constructor..." << endl;
        }

        virtual ~pdn_tree_unit_test()
        {
            // You can do clean-up work that doesn't throw exception here.
            cout << "\t[pdn_tree_unit_test] Deconstructor..." << endl;
        }

        // If the constructor and destructor are not enough for setting up
        // and cleaning up each test, you can define the following methods.

        // Code here will be called immediately after the constructor (right before each test)
        virtual void SetUp();

        // Code here will be called immediately after each test (right before the destructor)
        virtual void TearDown();

        // Objects declared here can be used by all tests in the test case for Complex.

        pdn_tree test1;

};

class pdn_tree_performance_test : public ::testing::Test {
    protected:
        pdn_tree_performance_test()
        :   layer_7(7, pdn_model::horizontal),
            layer_6(6, pdn_model::vertical)
        {
            // You can do set-up work for each test here.
            cout << "\t[pdn_tree_performance_test] Constructor..." << endl;
        }

        virtual ~pdn_tree_performance_test()
        {
            // You can do clean-up work that doesn't throw exception here.
            cout << "\t[pdn_tree_performance_test] Deconstructor..." << endl;
        }

        // If the constructor and destructor are not enough for setting up
        // and cleaning up each test, you can define the following methods.

        // Code here will be called immediately after the constructor (right before each test)
        virtual void SetUp();

        // Code here will be called immediately after each test (right before the destructor)
        virtual void TearDown();

        // Objects declared here can be used by all tests in the test case for Complex.

        pdn_tree layer_7, layer_6;

};

#endif
