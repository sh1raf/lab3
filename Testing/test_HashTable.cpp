#include <iostream>
#include <string>
#include <vector>
#define DISABLE_SERIALIZATION 1
#define BOOST_TEST_MODULE HashTableTests
#include <boost/test/included/unit_test.hpp>

#include "../Containers/hashtable.hpp"

using namespace std;

BOOST_AUTO_TEST_SUITE(HashTableExtendedTests)

BOOST_AUTO_TEST_CASE(HashTableCollisionTesting) {
    ChainHashTable<int, int> table(5);
    
    table.insert(1, 100);
    table.insert(6, 200);
    table.insert(11, 300);
    table.insert(16, 400);
    
    BOOST_TEST(table.getSize() == 4);
    BOOST_TEST(table.search(1) == 100);
    BOOST_TEST(table.search(6) == 200);
    BOOST_TEST(table.search(11) == 300);
    BOOST_TEST(table.search(16) == 400);
    
    BOOST_TEST(table.remove(6) == true);
    BOOST_TEST(table.contains(6) == false);
    BOOST_TEST(table.search(1) == 100);
    BOOST_TEST(table.search(11) == 300);
    BOOST_TEST(table.search(16) == 400);
    
    BOOST_TEST(table.remove(1) == true);
    BOOST_TEST(table.contains(1) == false);
}

BOOST_AUTO_TEST_CASE(HashTableEmptyOperations) {
    ChainHashTable<int, int> table;
    
    BOOST_TEST(table.contains(1) == false);
    BOOST_TEST(table.search(1) == 0);
    BOOST_TEST(table.remove(1) == false);
    BOOST_TEST(table.isEmpty() == true);
    BOOST_TEST(table.getSize() == 0);
}

BOOST_AUTO_TEST_CASE(HashTableStringKeys) {
    ChainHashTable<string, string> table;
    
    table.insert("key1", "value1");
    table.insert("key2", "value2");
    table.insert("key3", "value3");
    
    BOOST_TEST(table.search("key1") == "value1");
    BOOST_TEST(table.search("key2") == "value2");
    BOOST_TEST(table.search("key3") == "value3");
    
    BOOST_TEST(table.remove("key2") == true);
    BOOST_TEST(table.contains("key2") == false);
}

BOOST_AUTO_TEST_CASE(HashTableCopyOperations) {
    ChainHashTable<int, string> table1;
    
    table1.insert(1, "one");
    table1.insert(2, "two");
    table1.insert(3, "three");
    
    ChainHashTable<int, string> table2(table1);
    BOOST_TEST(table2.getSize() == 3);
    BOOST_TEST(table2.search(1) == "one");
    BOOST_TEST(table2.search(2) == "two");
    
    ChainHashTable<int, string> table3;
    table3 = table1;
    BOOST_TEST(table3.getSize() == 3);
    BOOST_TEST(table3.search(3) == "three");
}

BOOST_AUTO_TEST_CASE(HashTableLargeOperations) {
    ChainHashTable<int, int> table;
    
    for (int i = 0; i < 1000; i++) {
        table.insert(i, i * 10);
    }
    
    BOOST_TEST(table.getSize() == 1000);
    
    for (int i = 0; i < 1000; i++) {
        BOOST_TEST(table.search(i) == i * 10);
    }
    
    for (int i = 0; i < 1000; i += 2) {
        table.remove(i);
    }
    
    BOOST_TEST(table.getSize() == 500);
    
    for (int i = 0; i < 1000; i++) {
        if (i % 2 == 0) {
            BOOST_TEST(table.contains(i) == false);
        } else {
            BOOST_TEST(table.contains(i) == true);
        }
    }
}

BOOST_AUTO_TEST_SUITE_END()