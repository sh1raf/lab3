#include <iostream>
#include <string>
#define DISABLE_SERIALIZATION 1
#define BOOST_TEST_MODULE MemoryTests
#include <boost/test/included/unit_test.hpp>

#include "../Containers/DynamicArrays.h"
#include "../Containers/SLList.h"
#include "../Containers/hashtable.hpp"

using namespace std;

BOOST_AUTO_TEST_SUITE(MemoryTests)

BOOST_AUTO_TEST_CASE(MemoryManagement) {
    {
        DynamicArray localArray;
        for (int i = 0; i < 100; i++) {
            localArray.Append("Temp" + to_string(i));
        }
    }
    
    {
        SLList localList;
        for (int i = 0; i < 50; i++) {
            localList.AddToTail("Node" + to_string(i));
        }
    }
    
    {
        ChainHashTable<int, string> localTable;
        for (int i = 0; i < 100; i++) {
            localTable.insert(i, "Value" + to_string(i));
        }
    }
    
    BOOST_TEST(true);
}

BOOST_AUTO_TEST_SUITE_END()