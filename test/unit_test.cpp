#include "metal.hpp"
#include "pdn_tree.hpp"
#include "unit_test.hpp"

using namespace pdn_model;
using std::cout;
using std::endl;

void pdn_tree_unit_test::SetUp() {
  cout << "\t[pdn_tree_unit_test] Setup resources..." << endl;

  // insert metals
  for (int i = 10; i < 100; i += 20) {
    test1.insert(0, i, 100, i, string("Power"));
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

  pdn_tree<string>::iterator it = test1.begin();
  EXPECT_EQ(
      *it,
      metal<string>(0, 10, 100, 10, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 30, 100, 30, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 50, 100, 50, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 70, 100, 70, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 90, 100, 90, 0, pdn_model::horizontal, string("Power")));
  it++;
  ASSERT_EQ(it, test1.end());
}

TEST_F(pdn_tree_unit_test, test1_insert1) {

  // insert extra metals & legalization
  for (int i = 10; i < 100; i += 20) {
    test1.insert(100, i, 300, i, string("Power"));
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

  pdn_tree<string>::iterator it = test1.begin();
  EXPECT_EQ(
      *it,
      metal<string>(0, 10, 100, 10, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                100, 10, 300, 10, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 30, 100, 30, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                100, 30, 300, 30, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 50, 100, 50, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                100, 50, 300, 50, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 70, 100, 70, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                100, 70, 300, 70, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 90, 100, 90, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                100, 90, 300, 90, 0, pdn_model::horizontal, string("Power")));
  it++;
  ASSERT_EQ(it, test1.end());
}

TEST_F(pdn_tree_unit_test, test1_merge1) {

  // insert extra metals & legalization
  for (int i = 10; i < 100; i += 20) {
    test1.insert(100, i, 300, i, string("Power"));
  }

  pdn_tree<string>::iterator it;
  for (it = test1.begin(); it != test1.end();) {
    pdn_tree<string>::iterator pre_it = it;
    it++;
    if (it == test1.end()) {
      break;
    }
    if (test1.get_horizontal_vertical() == pdn_model::vertical) {
      if (pre_it->start_x() == it->start_x() &&
          pre_it->end_y() >= it->start_y()) {
        it = test1.merge(pre_it, it);
      }
    } else {
      // horizontal
      if (pre_it->start_y() == it->start_y() &&
          pre_it->end_x() >= it->start_x()) {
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
  EXPECT_EQ(
      *it,
      metal<string>(0, 10, 300, 10, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 30, 300, 30, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 50, 300, 50, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 70, 300, 70, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 90, 300, 90, 0, pdn_model::horizontal, string("Power")));
  it++;
  ASSERT_EQ(it, test1.end());
}

TEST_F(pdn_tree_unit_test, test1_merge2) {

  // insert extra metals & legalization
  for (int i = 10; i < 100; i += 20) {
    test1.insert(-100, i, 100, i, string("Power"));
  }

  pdn_tree<string>::iterator it;
  for (it = test1.begin(); it != test1.end();) {
    pdn_tree<string>::iterator pre_it = it;
    it++;
    if (it == test1.end()) {
      break;
    }
    if (test1.get_horizontal_vertical() == pdn_model::vertical) {
      if (pre_it->start_x() == it->start_x() &&
          pre_it->end_y() >= it->start_y()) {
        it = test1.merge(pre_it, it);
      }
    } else {
      // horizontal
      if (pre_it->start_y() == it->start_y() &&
          pre_it->end_x() >= it->start_x()) {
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
  EXPECT_EQ(*it,
            metal<string>(
                -100, 10, 100, 10, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                -100, 30, 100, 30, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                -100, 50, 100, 50, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                -100, 70, 100, 70, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                -100, 90, 100, 90, 0, pdn_model::horizontal, string("Power")));
  it++;
  ASSERT_EQ(it, test1.end());
}

TEST_F(pdn_tree_unit_test, test1_merge3) {

  // insert extra metals & legalization
  for (int i = 10; i < 100; i += 20) {
    test1.insert(100, i, 300, i, string("Power"));
  }

  ASSERT_TRUE(test1.legalization());

  /**
   * expect output
   *
   * METAL 0 10 300 10 0 H
   * METAL 0 30 300 30 0 H
   * METAL 0 50 300 50 0 H
   * METAL 0 70 300 70 0 H
   * METAL 0 90 300 90 0 H
   */

  pdn_tree<string>::iterator it = test1.begin();
  EXPECT_EQ(
      *it,
      metal<string>(0, 10, 300, 10, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 30, 300, 30, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 50, 300, 50, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 70, 300, 70, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 90, 300, 90, 0, pdn_model::horizontal, string("Power")));
  it++;
  ASSERT_EQ(it, test1.end());
}

TEST_F(pdn_tree_unit_test, test1_merge4) {

  // insert extra metals & legalization
  for (int i = 10; i < 100; i += 20) {
    test1.insert(-100, i, 100, i, string("Power"));
  }

  ASSERT_TRUE(test1.legalization());

  /**
   * expect output
   *
   * METAL -100 10 100 10 0 H
   * METAL -100 30 100 30 0 H
   * METAL -100 50 100 50 0 H
   * METAL -100 70 100 70 0 H
   * METAL -100 90 100 90 0 H
   */

  pdn_tree<string>::iterator it = test1.begin();
  EXPECT_EQ(*it,
            metal<string>(
                -100, 10, 100, 10, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                -100, 30, 100, 30, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                -100, 50, 100, 50, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                -100, 70, 100, 70, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                -100, 90, 100, 90, 0, pdn_model::horizontal, string("Power")));
  it++;
  ASSERT_EQ(it, test1.end());
}

TEST_F(pdn_tree_unit_test, test1_split1) {

  // extend metals
  pdn_tree<string>::iterator it;
  for (it = test1.begin(); it != test1.end(); it++) {
    it->shrink_extend(0, 0, 200, 0);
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
  EXPECT_EQ(
      *it,
      metal<string>(0, 10, 300, 10, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 30, 300, 30, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 50, 300, 50, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 70, 300, 70, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 90, 300, 90, 0, pdn_model::horizontal, string("Power")));
  it++;
  ASSERT_EQ(it, test1.end());

  // split metals
  for (it = test1.begin(); it != test1.end(); it++) {
    pdn_tree<string>::iterator result = test1.split(it, 100).second;
    if (result != test1.end()) {
      it = result;
    }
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

  it = test1.begin();
  EXPECT_EQ(
      *it,
      metal<string>(0, 10, 100, 10, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                100, 10, 300, 10, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 30, 100, 30, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                100, 30, 300, 30, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 50, 100, 50, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                100, 50, 300, 50, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 70, 100, 70, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                100, 70, 300, 70, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(
      *it,
      metal<string>(0, 90, 100, 90, 0, pdn_model::horizontal, string("Power")));
  it++;
  EXPECT_EQ(*it,
            metal<string>(
                100, 90, 300, 90, 0, pdn_model::horizontal, string("Power")));
  it++;
  ASSERT_EQ(it, test1.end());
}

TEST_F(pdn_tree_unit_test, test1_find1) {

  // insert extra metals & legalization
  for (int i = 10; i < 100; i += 20) {
    test1.insert(100, i, 300, i, string("Power"));
  }

  /**
   * expect data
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

  EXPECT_NE(test1.find(10), test1.end());
  EXPECT_EQ(
      *test1.find(10),
      metal<string>(0, 10, 100, 10, 0, pdn_model::horizontal, string("Power")));
  EXPECT_EQ(test1.find(20), test1.end());
  EXPECT_NE(test1.find(30), test1.end());
  EXPECT_EQ(
      *test1.find(30),
      metal<string>(0, 30, 100, 30, 0, pdn_model::horizontal, string("Power")));
}

TEST_F(pdn_tree_unit_test, test1_find2) {

  // insert extra metals & legalization
  for (int i = 10; i < 100; i += 20) {
    test1.insert(100, i, 300, i, string("Power"));
  }

  /**
   * expect data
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

  EXPECT_NE(test1.upper_bound(10), test1.end());
  EXPECT_EQ(
      *test1.upper_bound(10),
      metal<string>(0, 30, 100, 30, 0, pdn_model::horizontal, string("Power")));
  EXPECT_NE(test1.upper_bound(20), test1.end());
  EXPECT_EQ(
      *test1.upper_bound(20),
      metal<string>(0, 30, 100, 30, 0, pdn_model::horizontal, string("Power")));
  EXPECT_NE(test1.upper_bound(30), test1.end());
  EXPECT_EQ(
      *test1.upper_bound(30),
      metal<string>(0, 50, 100, 50, 0, pdn_model::horizontal, string("Power")));
}

TEST_F(pdn_tree_unit_test, test1_find3) {

  // insert extra metals & legalization
  for (int i = 10; i < 100; i += 20) {
    test1.insert(100, i, 300, i, string("Power"));
  }

  /**
   * expect data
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

  EXPECT_NE(test1.lower_bound(10), test1.end());
  EXPECT_EQ(
      *test1.lower_bound(10),
      metal<string>(0, 10, 100, 10, 0, pdn_model::horizontal, string("Power")));
  EXPECT_NE(test1.lower_bound(20), test1.end());
  EXPECT_EQ(
      *test1.lower_bound(20),
      metal<string>(0, 30, 100, 30, 0, pdn_model::horizontal, string("Power")));
  EXPECT_NE(test1.lower_bound(30), test1.end());
  EXPECT_EQ(
      *test1.lower_bound(30),
      metal<string>(0, 30, 100, 30, 0, pdn_model::horizontal, string("Power")));
}

void pdn_tree_performance_test::SetUp() {
  cout << "\t[pdn_tree_performance_test] Setup resources..." << endl;

  // create_power_straps  -direction horizontal  -start_at 303.000
  // -num_placement_strap 110 -increment_x_or_y 20 -nets  {VDD VSS}  -layer M7
  // -width 2
  // create_power_straps  -direction vertical  -start_at 300.500
  // -num_placement_strap 69 -increment_x_or_y 32 -nets  {VDD}  -layer M6 -width
  // 1
  // create_power_straps  -direction vertical  -start_at 305.500
  // -num_placement_strap 50 -increment_x_or_y 44 -nets  {VSS}  -layer M6 -width
  // 1
  // insert metals 7
  int start = 303000;
  int pitch = 20000;
  int width = 2000;
  int count = 110;
  for (int i = 0; i < count; i++) {
    layer_7.insert(297880,
                   start - (width / 2),
                   2502016,
                   start + (width / 2),
                   string("Power"));
    layer_7.insert(299000,
                   start - (width / 2) + 600,
                   2500896,
                   start + (width / 2) + 600,
                   string("Ground"));
    start += pitch;
  }
  // insert metals 6 VDD
  start = 300500;
  pitch = 32000;
  width = 1000;
  count = 69;
  for (int i = 0; i < count; i++) {
    layer_6.insert(start - (width / 2),
                   295400,
                   start + (width / 2),
                   2503280,
                   string("Power"));
    start += pitch;
  }
  // insert metals 6 VSS
  start = 305500;
  pitch = 44000;
  width = 1000;
  count = 50;
  for (int i = 0; i < count; i++) {
    layer_6.insert(start - (width / 2),
                   298000,
                   start + (width / 2),
                   2500680,
                   string("Ground"));
    start += pitch;
  }
}

void pdn_tree_performance_test::TearDown() {
  cout << "\t[pdn_tree_performance_test] Teardown resources..." << endl;
}

TEST_F(pdn_tree_performance_test, init) {}

TEST_F(pdn_tree_performance_test, via_gen) {
  unsigned via_count = 0;
  for (pdn_tree<string>::iterator layer_6_it = layer_6.begin();
       layer_6_it != layer_6.end();
       layer_6_it++) {
    for (pdn_tree<string>::iterator layer_7_it = layer_7.begin();
         layer_7_it != layer_7.end();
         layer_7_it++) {
      if (layer_6_it->net_type() == layer_7_it->net_type()) {
        // cout << layer_6_it->start_x() << "\t" << layer_7_it->start_y() <<
        // "\t"
        //    << layer_6_it->end_x() << "\t" << layer_7_it->end_y() << endl;
        via_count++;
      }
    }
  }
  EXPECT_EQ(via_count, ((50 + 69) * 110));
}

TEST_F(pdn_tree_performance_test, split_grid) {
  unsigned layer_6_split_count = 0;
  for (pdn_tree<string>::iterator layer_6_it = layer_6.begin();
       layer_6_it != layer_6.end();
       layer_6_it++) {
    for (pdn_tree<string>::iterator layer_7_it = layer_7.begin();
         layer_7_it != layer_7.end();
         layer_7_it++) {
      // seek to last layer 7 metal in same row
      for (int i = 0; i < layer_6_split_count; i++) {
        layer_7_it++;
      }
      // cout << layer_6_it->start_x() << "\t" << layer_7_it->start_y() << "\t"
      //    << layer_6_it->end_x() << "\t" << layer_7_it->end_y() << endl;
      // split metals
      pdn_tree<string>::iterator result =
          layer_6.split(layer_6_it, layer_7_it->start_y()).second;
      if (result != layer_6.end()) {
        layer_6_it = result;
      }
      result = layer_7.split(layer_7_it, layer_6_it->start_x()).second;
      if (result != layer_7.end()) {
        layer_7_it = result;
      }
    }
    layer_6_split_count++;
  }
  unsigned metal_count = 0;
  for (pdn_tree<string>::iterator layer_6_it = layer_6.begin();
       layer_6_it != layer_6.end();
       layer_6_it++) {
    metal_count++;
  }
  for (pdn_tree<string>::iterator layer_7_it = layer_7.begin();
       layer_7_it != layer_7.end();
       layer_7_it++) {
    metal_count++;
  }
  EXPECT_EQ(metal_count,
            ((69 + 50) * (110 * 2 + 1) + (110 * 2) * (69 + 50 + 1)));
}

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
