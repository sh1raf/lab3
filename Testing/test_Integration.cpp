#include <iostream>
#include <string>
#include <vector>
#define DISABLE_SERIALIZATION 1
#define BOOST_TEST_MODULE IntegrationTests
#include <boost/test/included/unit_test.hpp>

#include "../Containers/DynamicArrays.h"
#include "../Containers/SLList.h"
#include "../Containers/Stack.h"
#include "../Containers/Queue.h"
#include "../Containers/hashtable.hpp"
#include "../Containers/rbtree.h"

using namespace std;

BOOST_AUTO_TEST_SUITE(IntegrationTests)

BOOST_AUTO_TEST_CASE(MultipleStructuresIntegration) {
    DynamicArray arr;
    for (int i = 0; i < 10; i++) {
        arr.Append("Data" + to_string(i));
    }
    
    SLList list;
    for (int i = 0; i < arr.GetSize(); i++) {
        list.AddToTail(arr.GetAt(i));
    }
    
    Stack stack;
    SLNode* current = list.GetHead();
    while (current != nullptr) {
        stack.Push(current->value);
        current = current->next;
    }
    
    Queue queue;
    while (!stack.IsEmpty()) {
        queue.Enqueue(stack.Pop());
    }
    
    BOOST_TEST(queue.GetSize() == 10);
    
    ChainHashTable<int, string> table;
    int index = 0;
    while (!queue.IsEmpty()) {
        table.insert(index++, queue.Dequeue());
    }
    
    BOOST_TEST(table.getSize() == 10);
}

BOOST_AUTO_TEST_CASE(HashTableAndTreeIntegration) {
    ChainHashTable<int, int> table;
    RBTree tree;
    
    for (int i = 1; i <= 100; i++) {
        table.insert(i, i * 10);
        tree.Insert(i * 10);
    }
    
    for (int i = 1; i <= 100; i += 3) {
        table.remove(i);
        tree.Delete(i * 10);
    }
    
    for (int i = 1; i <= 100; i++) {
        if (i % 3 == 1) {
            BOOST_TEST(table.contains(i) == false);
            BOOST_TEST(tree.Find(i * 10) == false);
        } else {
            BOOST_TEST(table.contains(i) == true);
            BOOST_TEST(tree.Find(i * 10) == true);
        }
    }
}

BOOST_AUTO_TEST_SUITE_END()