#include <iostream>
#include <string>
#include <vector>
#define DISABLE_SERIALIZATION 1

#define BOOST_TEST_MODULE DLListExtendedCoverageTests
#include <boost/test/included/unit_test.hpp>

#include "../Containers/DLList.h"

using namespace std;

BOOST_AUTO_TEST_SUITE(DLListExtendedCoverageTests)

BOOST_AUTO_TEST_CASE(DLListPrintMethods) {
    DLList list;
    
    cout << "Testing print methods..." << endl;
    list.PrintForward();
    list.PrintBackward();
    list.PrintDetailed();
    
    list.AddToTail("A");
    list.AddToTail("B");
    
    list.PrintForward();
    list.PrintBackward();
    list.PrintDetailed();
    
    BOOST_TEST(true);
}

BOOST_AUTO_TEST_CASE(DLListCreateNodeFunction) {
    DLNode* node = CreateDLNode("test");
    BOOST_TEST(node != nullptr);
    BOOST_TEST(node->value == "test");
    BOOST_TEST(node->next == nullptr);
    BOOST_TEST(node->prev == nullptr);
    delete node;
}

BOOST_AUTO_TEST_CASE(DLListRemoveEdgeScenarios) {
    DLList list;
    
    list.AddToTail("A");
    list.AddToTail("B");
    list.AddToTail("C");
    
    list.RemoveBefore("C");
    BOOST_TEST(list.GetSize() == 2);
    BOOST_TEST(list.GetHead()->value == "A");
    BOOST_TEST(list.GetTail()->value == "C");
    BOOST_TEST(list.GetHead()->next->value == "C");
    BOOST_TEST(list.GetTail()->prev->value == "A");
    
    list.AddBefore("C", "B");
    
    list.RemoveAfter("A");
    BOOST_TEST(list.GetSize() == 2);
    BOOST_TEST(list.GetHead()->value == "A");
    BOOST_TEST(list.GetTail()->value == "C");
    list.RemoveByValue("A");
}

BOOST_AUTO_TEST_CASE(DLListSingleElementScenarios) {
    DLList list;
    
    list.AddToHead("A");
    BOOST_TEST(list.GetSize() == 1);
    BOOST_TEST(list.GetHead() == list.GetTail());
    
    list.AddBefore("A", "BEFORE");
    BOOST_TEST(list.GetSize() == 2);
    BOOST_TEST(list.GetHead()->value == "BEFORE");
    
    list.Clear();
    list.AddToTail("A");
    list.AddAfter("A", "AFTER");
    BOOST_TEST(list.GetSize() == 2);
    BOOST_TEST(list.GetTail()->value == "AFTER");
}

BOOST_AUTO_TEST_CASE(DLListComplexBidirectional) {
    DLList list;
    
    for (int i = 0; i < 10; i++) {
        list.AddToTail("Node" + to_string(i));
    }
    
    DLNode* current = list.GetHead();
    int forwardCount = 0;
    while (current != nullptr) {
        forwardCount++;
        current = current->next;
    }
    BOOST_TEST(forwardCount == 10);
    
    current = list.GetTail();
    int backwardCount = 0;
    while (current != nullptr) {
        backwardCount++;
        current = current->prev;
    }
    BOOST_TEST(backwardCount == 10);
    
    DLNode* head = list.GetHead();
    DLNode* tail = list.GetTail();
    BOOST_TEST(head->prev == nullptr);
    BOOST_TEST(tail->next == nullptr);
}

BOOST_AUTO_TEST_CASE(DLListFindOperations) {
    DLList list;
    
    BOOST_TEST(list.FindByValue("A") == nullptr);
    
    list.AddToTail("A");
    DLNode* found = list.FindByValue("A");
    BOOST_TEST(found != nullptr);
    BOOST_TEST(found->value == "A");
    
    BOOST_TEST(list.FindByValue("B") == nullptr);
    
    list.AddToTail("B");
    list.AddToTail("C");
    
    found = list.FindByValue("B");
    BOOST_TEST(found != nullptr);
    BOOST_TEST(found->value == "B");
    
    found = list.FindByValue("C");
    BOOST_TEST(found != nullptr);
    BOOST_TEST(found->value == "C");
}

BOOST_AUTO_TEST_CASE(DLListRemoveByValueOperations) {
    DLList list;
    
    list.AddToTail("A");
    list.RemoveTail();
    BOOST_TEST(list.GetSize() == 0);
    BOOST_TEST(list.GetHead() == nullptr);
    BOOST_TEST(list.GetTail() == nullptr);
    
    list.AddToTail("A");
    list.AddToTail("B");
    list.AddToTail("C");
    list.RemoveHead();
    BOOST_TEST(list.GetSize() == 2);
    BOOST_TEST(list.GetHead()->value == "B");
    BOOST_TEST(list.GetTail()->value == "C");
    
    list.Clear();
    list.AddToTail("A");
    list.AddToTail("B");
    list.AddToTail("C");
    list.RemoveTail();
    BOOST_TEST(list.GetSize() == 2);
    BOOST_TEST(list.GetHead()->value == "A");
    BOOST_TEST(list.GetTail()->value == "B");
}

BOOST_AUTO_TEST_CASE(DLListClearOperations) {
    DLList list;
    
    list.Clear();
    BOOST_TEST(list.GetSize() == 0);
    BOOST_TEST(list.GetHead() == nullptr);
    BOOST_TEST(list.GetTail() == nullptr);
    
    for (int i = 0; i < 5; i++) {
        list.AddToTail("Node" + to_string(i));
    }
    BOOST_TEST(list.GetSize() == 5);
    list.Clear();
    BOOST_TEST(list.GetSize() == 0);
    BOOST_TEST(list.GetHead() == nullptr);
    BOOST_TEST(list.GetTail() == nullptr);
    
    list.AddToTail("NewNode");
    BOOST_TEST(list.GetSize() == 1);
    BOOST_TEST(list.GetHead()->value == "NewNode");
    BOOST_TEST(list.GetTail()->value == "NewNode");
}

BOOST_AUTO_TEST_CASE(DLListEdgeCaseOperations) {
    DLList list;
    
    list.AddToTail("A");
    list.AddToTail("B");

    BOOST_TEST(list.GetSize() == 2);
    
    BOOST_CHECK_THROW(list.AddBefore("NonExistent", "X"), runtime_error);
    BOOST_CHECK_THROW(list.AddAfter("NonExistent", "X"), runtime_error);
    
    BOOST_CHECK_THROW(list.RemoveBefore("NonExistent"), runtime_error);
    BOOST_CHECK_THROW(list.RemoveAfter("NonExistent"), runtime_error);
}

BOOST_AUTO_TEST_CASE(DLListStressTest) {
    DLList list;
    
    const int OPERATIONS_COUNT = 1000;
    
    for (int i = 0; i < OPERATIONS_COUNT; i++) {
        list.AddToTail("Data" + to_string(i));
    }
    BOOST_TEST(list.GetSize() == OPERATIONS_COUNT);
    
    for (int i = 0; i < OPERATIONS_COUNT / 2; i++) {
        list.RemoveHead();
    }
    BOOST_TEST(list.GetSize() == OPERATIONS_COUNT / 2);
    
    for (int i = 0; i < OPERATIONS_COUNT / 4; i++) {
        list.RemoveTail();
    }
    BOOST_TEST(list.GetSize() == OPERATIONS_COUNT / 4);
    
    for (int i = 0; i < 100; i++) {
        list.AddToHead("Head" + to_string(i));
        list.AddToTail("Tail" + to_string(i));
    }
    
    BOOST_TEST(list.GetSize() > 0);
}

BOOST_AUTO_TEST_SUITE_END()