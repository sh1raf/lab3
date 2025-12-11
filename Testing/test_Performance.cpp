#include <iostream>
#include <string>
#define DISABLE_SERIALIZATION 1
#define BOOST_TEST_MODULE PerformanceTests
#include <boost/test/included/unit_test.hpp>

#include "../Containers/DynamicArrays.h"
#include "../Containers/hashtable.hpp"
#include "../Containers/rbtree.h"

using namespace std;

BOOST_AUTO_TEST_SUITE(PerformanceTests)

BOOST_AUTO_TEST_CASE(LargeScaleOperations) {
    DynamicArray largeArray;
    for (int i = 0; i < 1000; i++) {
        largeArray.Append("Element" + to_string(i));
    }
    BOOST_TEST(largeArray.GetSize() == 1000);
    
    ChainHashTable<int, int> largeTable;
    for (int i = 0; i < 500; i++) {
        largeTable.insert(i, i * i);
    }
    BOOST_TEST(largeTable.getSize() == 500);
    
    RBTree largeTree;
    for (int i = 0; i < 200; i++) {
        largeTree.Insert(i);
    }
    BOOST_TEST(largeTree.IsEmpty() == false);
}

BOOST_AUTO_TEST_SUITE_END()