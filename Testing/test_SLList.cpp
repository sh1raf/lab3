#define BOOST_TEST_MODULE SLListExtendedTests
#include <boost/test/included/unit_test.hpp>
#define DISABLE_SERIALIZATION 1
#include "../Containers/SLList.h"

using namespace std;

BOOST_AUTO_TEST_SUITE(SLListExtendedCoverageTests)

BOOST_AUTO_TEST_CASE(SLListRemoveBeforeEdgeCases) {
    SLList list;
    
    BOOST_CHECK_THROW(list.RemoveBefore("A"), runtime_error);
    
    list.AddToTail("A");
    BOOST_CHECK_THROW(list.RemoveBefore("B"), runtime_error);
    BOOST_CHECK_THROW(list.RemoveBefore("A"), runtime_error);
    
    list.AddToTail("B");
    list.AddToTail("C");
    
    list.RemoveBefore("C");
    BOOST_TEST(list.GetSize() == 2);
    BOOST_TEST(list.GetHead()->value == "A");
    BOOST_TEST(list.GetTail()->value == "C");
    BOOST_TEST(list.GetHead()->next->value == "C");
    list.PrintForward();
}

BOOST_AUTO_TEST_CASE(SLListRemoveAfterEdgeCases) {
    SLList list;
    
    BOOST_CHECK_THROW(list.RemoveAfter("A"), runtime_error);
    
    list.AddToTail("A");
    BOOST_CHECK_THROW(list.RemoveAfter("B"), runtime_error);
    BOOST_CHECK_THROW(list.RemoveAfter("A"), runtime_error);
    
    list.AddToTail("B");
    list.RemoveAfter("A");
    BOOST_TEST(list.GetSize() == 1);
    BOOST_TEST(list.GetHead()->value == "A");
    BOOST_TEST(list.GetTail()->value == "A");
}

BOOST_AUTO_TEST_CASE(SLListSingleElementOperations) {
    SLList list;
    
    list.AddToHead("A");
    BOOST_TEST(list.GetSize() == 1);
    BOOST_TEST(list.GetHead() == list.GetTail());
    
    list.RemoveTail();
    BOOST_TEST(list.IsEmpty() == true);
    
    list.AddToTail("B");
    list.RemoveHead();
    BOOST_TEST(list.IsEmpty() == true);
}

BOOST_AUTO_TEST_CASE(SLListComplexRemoveScenarios) {
    SLList list;
    
    list.AddToTail("A");
    list.AddToTail("B");
    list.AddToTail("C");
    
    list.RemoveByValue("B");
    BOOST_TEST(list.GetSize() == 2);
    BOOST_TEST(list.GetHead()->value == "A");
    BOOST_TEST(list.GetTail()->value == "C");
    BOOST_TEST(list.GetHead()->next->value == "C");
    
    list.RemoveByValue("C");
    BOOST_TEST(list.GetSize() == 1);
    BOOST_TEST(list.GetHead()->value == "A");
    BOOST_TEST(list.GetTail()->value == "A");
    
    list.RemoveByValue("A");
    BOOST_TEST(list.IsEmpty() == true);
}

BOOST_AUTO_TEST_CASE(SLListDestructorAndMemory) {
    {
        SLList list;
        for (int i = 0; i < 10; i++) {
            list.AddToTail("Node" + to_string(i));
        }
    }
    BOOST_TEST(true);
}

BOOST_AUTO_TEST_CASE(SLListFindEdgeCases) {
    SLList list;
    
    BOOST_TEST(list.FindByValue("anything") == nullptr);
    
    list.AddToTail("A");
    list.AddToTail("B");
    BOOST_TEST(list.FindByValue("C") == nullptr);
    
    SLNode* foundA = list.FindByValue("A");
    BOOST_TEST(foundA != nullptr);
    BOOST_TEST(foundA->value == "A");
    
    SLNode* foundB = list.FindByValue("B");
    BOOST_TEST(foundB != nullptr);
    BOOST_TEST(foundB->value == "B");
}

BOOST_AUTO_TEST_CASE(SLListClearOperations) {
    SLList list;
    
    BOOST_TEST(list.IsEmpty() == true);
    BOOST_TEST(list.GetSize() == 0);
    
    for (int i = 0; i < 5; i++) {
        list.AddToTail("Node" + to_string(i));
    }
    BOOST_TEST(list.GetSize() == 5);
    
    for (int i = 0; i < 5; i++) {
        list.RemoveTail();
    }
    BOOST_TEST(list.IsEmpty() == true);
    BOOST_TEST(list.GetSize() == 0);
    BOOST_TEST(list.GetHead() == nullptr);
    BOOST_TEST(list.GetTail() == nullptr);
    
    list.AddToTail("NewNode");
    BOOST_TEST(list.GetSize() == 1);
    BOOST_TEST(list.GetHead()->value == "NewNode");
    BOOST_TEST(list.GetTail()->value == "NewNode");
}

BOOST_AUTO_TEST_CASE(SLListAddBeforeOperations) {
    SLList list;
    
    BOOST_CHECK_THROW(list.AddBefore("A", "B"), runtime_error);
    
    list.AddToTail("A");
    BOOST_CHECK_THROW(list.AddBefore("B", "C"), runtime_error);
    
    list.AddBefore("A", "NewHead");
    BOOST_TEST(list.GetSize() == 2);
    BOOST_TEST(list.GetHead()->value == "NewHead");
    BOOST_TEST(list.GetTail()->value == "A");
    BOOST_TEST(list.GetHead()->next->value == "A");
    
    list.AddToTail("C");
    list.AddBefore("C", "B");
    BOOST_TEST(list.GetSize() == 4);
    
    SLNode* current = list.GetHead();
    BOOST_TEST(current->value == "NewHead");
    BOOST_TEST(current->next->value == "A");
    BOOST_TEST(current->next->next->value == "B");
    BOOST_TEST(current->next->next->next->value == "C");
}

BOOST_AUTO_TEST_CASE(SLListAddAfterOperations) {
    SLList list;
    
    BOOST_CHECK_THROW(list.AddAfter("A", "B"), runtime_error);
    
    list.AddToTail("A");
    BOOST_CHECK_THROW(list.AddAfter("B", "C"), runtime_error);
    
    list.AddAfter("A", "B");
    BOOST_TEST(list.GetSize() == 2);
    BOOST_TEST(list.GetHead()->value == "A");
    BOOST_TEST(list.GetTail()->value == "B");
    BOOST_TEST(list.GetHead()->next->value == "B");
    
    list.AddAfter("A", "A1");
    BOOST_TEST(list.GetSize() == 3);
    
    SLNode* current = list.GetHead();
    BOOST_TEST(current->value == "A");
    BOOST_TEST(current->next->value == "A1");
    BOOST_TEST(current->next->next->value == "B");
}

BOOST_AUTO_TEST_CASE(SLListStressTest) {
    SLList list;
    
    const int OPERATIONS_COUNT = 1000;
    
    for (int i = 0; i < OPERATIONS_COUNT; i++) {
        list.AddToTail("Tail" + to_string(i));
    }
    BOOST_TEST(list.GetSize() == OPERATIONS_COUNT);
    
    for (int i = 0; i < OPERATIONS_COUNT; i++) {
        list.AddToHead("Head" + to_string(i));
    }
    BOOST_TEST(list.GetSize() == OPERATIONS_COUNT * 2);
    
    for (int i = 0; i < OPERATIONS_COUNT; i++) {
        list.RemoveHead();
    }
    BOOST_TEST(list.GetSize() == OPERATIONS_COUNT);
    
    for (int i = 0; i < OPERATIONS_COUNT / 2; i++) {
        list.RemoveTail();
    }
    BOOST_TEST(list.GetSize() == OPERATIONS_COUNT / 2);
    
    for (int i = 0; i < 100; i++) {
        list.AddToHead("MixedHead" + to_string(i));
        list.AddToTail("MixedTail" + to_string(i));
        list.RemoveByValue("MixedHead" + to_string(i));
    }
    
    BOOST_TEST(list.GetSize() > 0);
}

BOOST_AUTO_TEST_CASE(SLListBoundaryConditions) {
    SLList list;
    
    BOOST_TEST(list.IsEmpty() == true);
    BOOST_TEST(list.GetSize() == 0);
    BOOST_TEST(list.GetHead() == nullptr);
    BOOST_TEST(list.GetTail() == nullptr);
    
    BOOST_CHECK_THROW(list.RemoveHead(), runtime_error);
    BOOST_CHECK_THROW(list.RemoveTail(), runtime_error);

    BOOST_CHECK_THROW(list.RemoveBefore("A"), runtime_error);
    BOOST_CHECK_THROW(list.RemoveAfter("A"), runtime_error);
    BOOST_TEST(list.FindByValue("A") == nullptr);
    
    list.AddToHead("Single");
    BOOST_TEST(list.IsEmpty() == false);
    BOOST_TEST(list.GetSize() == 1);
    BOOST_TEST(list.GetHead() == list.GetTail());
    
    list.RemoveHead();
    BOOST_TEST(list.IsEmpty() == true);
    BOOST_TEST(list.GetSize() == 0);
    BOOST_TEST(list.GetHead() == nullptr);
    BOOST_TEST(list.GetTail() == nullptr);
}

BOOST_AUTO_TEST_SUITE_END()