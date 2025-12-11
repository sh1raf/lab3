#include <iostream>
#include <string>
#include <stdexcept>
#define DISABLE_SERIALIZATION 1
#define BOOST_TEST_MODULE DynamicArrayTests
#include <boost/test/included/unit_test.hpp>

#include "../Containers/DynamicArrays.h"

using namespace std;

BOOST_AUTO_TEST_SUITE(DynamicArraysExtendedTests)

BOOST_AUTO_TEST_CASE(DynamicArrayBoundaryTesting) {
    DynamicArray arr(2);
    
    arr.Append("A");
    arr.Append("B");
    BOOST_TEST(arr.GetCapacity() == 2);
    BOOST_TEST(arr.GetSize() == 2);
    
    arr.Append("C");
    BOOST_TEST(arr.GetCapacity() > 2);
    BOOST_TEST(arr.GetSize() == 3);
    BOOST_TEST(arr.GetAt(2) == "C");
}

BOOST_AUTO_TEST_CASE(DynamicArrayInsertBoundaries) {
    DynamicArray arr;
    
    arr.Insert(0, "first");
    BOOST_TEST(arr.GetAt(0) == "first");
    
    arr.Insert(1, "last");
    BOOST_TEST(arr.GetAt(1) == "last");
    
    arr.Insert(1, "middle");
    BOOST_TEST(arr.GetAt(1) == "middle");
    BOOST_TEST(arr.GetSize() == 3);
    
    arr.Insert(0, "new_first");
    BOOST_TEST(arr.GetAt(0) == "new_first");
    
    arr.Insert(4, "new_last");
    BOOST_TEST(arr.GetAt(4) == "new_last");
    arr.Print();
}

BOOST_AUTO_TEST_CASE(DynamicArrayOperatorAccess) {
    DynamicArray arr;
    arr.Append("A");
    arr.Append("B");
    
    BOOST_TEST(arr[0] == "A");
    BOOST_TEST(arr[1] == "B");
    
    arr[1] = "modified";
    BOOST_TEST(arr[1] == "modified");
    BOOST_TEST(arr.GetAt(1) == "modified");
    
    const DynamicArray& const_arr = arr;
    BOOST_TEST(const_arr[0] == "A");
    
    BOOST_CHECK_THROW(arr[5], out_of_range);
    BOOST_CHECK_THROW(const_arr[5], out_of_range);
}

BOOST_AUTO_TEST_CASE(DynamicArrayCopyOperations) {
    DynamicArray arr1;
    arr1.Append("A");
    arr1.Append("B");
    arr1.Append("C");
    
    DynamicArray arr2(arr1);
    BOOST_TEST(arr2.GetSize() == 3);
    BOOST_TEST(arr2.GetAt(0) == "A");
    BOOST_TEST(arr2.GetAt(1) == "B");
    
    arr2[0] = "X";
    BOOST_TEST(arr1.GetAt(0) == "A");
    
    DynamicArray arr3;
    arr3 = arr1;
    BOOST_TEST(arr3.GetSize() == 3);
    BOOST_TEST(arr3.GetAt(2) == "C");
    
    arr3 = arr3;
    BOOST_TEST(arr3.GetSize() == 3);
}

BOOST_AUTO_TEST_CASE(DynamicArrayMultipleResize) {
    DynamicArray arr(2);
    
    for (int i = 0; i < 100; i++) {
        arr.Append("Element" + to_string(i));
    }
    
    BOOST_TEST(arr.GetSize() == 100);
    BOOST_TEST(arr.GetCapacity() >= 100);
    
    for (int i = 0; i < 100; i++) {
        BOOST_TEST(arr.GetAt(i) == "Element" + to_string(i));
    }
}

BOOST_AUTO_TEST_CASE(DynamicArrayComplexOperations) {
    DynamicArray arr;
    
    for (int i = 0; i < 10; i++) {
        arr.Append("A" + to_string(i));
    }
    
    arr.RemoveAt(5);
    BOOST_TEST(arr.GetSize() == 9);
    
    arr.Insert(5, "Inserted");
    BOOST_TEST(arr.GetAt(5) == "Inserted");
    
    arr.SetAt(3, "Modified");
    BOOST_TEST(arr.GetAt(3) == "Modified");
    
    BOOST_TEST(arr.Find("Inserted") == 5);
    BOOST_TEST(arr.Contains("Modified") == true);
    BOOST_TEST(arr.Contains("NonExistent") == false);
}

BOOST_AUTO_TEST_SUITE_END()