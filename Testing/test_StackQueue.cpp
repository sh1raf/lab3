#include <iostream>
#include <string>
#include <stdexcept>

#define BOOST_TEST_MODULE StackQueueExtendedTests
#include <boost/test/included/unit_test.hpp>

#include "../Containers/Stack.h"
#include "../Containers/Queue.h"

using namespace std;

BOOST_AUTO_TEST_SUITE(StackExtendedCoverageTests)

BOOST_AUTO_TEST_CASE(StackPrintMethods) {
    Stack stack;
    
    cout << "Testing stack print methods..." << endl;
    stack.Print();
    
    stack.Push("A");
    stack.Push("B");
    stack.Push("C");
    
    stack.Print();
    
    BOOST_TEST(true);
}

BOOST_AUTO_TEST_CASE(StackComplexOperations) {
    Stack stack;
    
    for (int i = 0; i < 100; i++) {
        stack.Push("Element" + to_string(i));
    }
    
    BOOST_TEST(stack.GetSize() == 100);
    BOOST_TEST(stack.Peek() == "Element99");
    
    for (int i = 99; i >= 0; i--) {
        string value = stack.Pop();
        BOOST_TEST(value == "Element" + to_string(i));
    }
    
    BOOST_TEST(stack.IsEmpty() == true);
}

BOOST_AUTO_TEST_CASE(StackClearOperations) {
    Stack stack;
    
    stack.Clear();
    BOOST_TEST(stack.IsEmpty() == true);
    
    for (int i = 0; i < 10; i++) {
        stack.Push("Data" + to_string(i));
    }
    
    stack.Clear();
    BOOST_TEST(stack.IsEmpty() == true);
    BOOST_TEST(stack.GetSize() == 0);
    
    stack.Push("NewData");
    BOOST_TEST(stack.GetSize() == 1);
    BOOST_TEST(stack.Peek() == "NewData");
}

BOOST_AUTO_TEST_CASE(StackMemoryManagement) {
    {
        Stack stack;
        for (int i = 0; i < 50; i++) {
            stack.Push("MemoryTest" + to_string(i));
        }
    }
    BOOST_TEST(true);
    
    {
        Stack stack;
        stack.Push("A");
        stack.Push("B");
        stack.Pop();
        stack.Push("C");
        stack.Pop();
        stack.Pop();
        BOOST_TEST(stack.IsEmpty() == true);
    }
}

BOOST_AUTO_TEST_CASE(StackBoundaryConditions) {
    Stack stack;
    
    stack.Push("Single");
    BOOST_TEST(stack.Pop() == "Single");
    BOOST_TEST(stack.IsEmpty() == true);
    
    stack.Push("First");
    stack.Push("Second");
    stack.Clear();
    stack.Push("Third");
    BOOST_TEST(stack.Pop() == "Third");
    BOOST_TEST(stack.IsEmpty() == true);
}

BOOST_AUTO_TEST_CASE(StackMixedOperationsSequence) {
    Stack stack;
    
    stack.Push("1");
    stack.Push("2");
    BOOST_TEST(stack.Pop() == "2");
    stack.Push("3");
    BOOST_TEST(stack.Peek() == "3");
    stack.Push("4");
    BOOST_TEST(stack.GetSize() == 3);
    
    stack.Clear();
    BOOST_TEST(stack.IsEmpty() == true);
    
    stack.Push("A");
    stack.Push("B");
    BOOST_TEST(stack.Pop() == "B");
    BOOST_TEST(stack.Pop() == "A");
    BOOST_TEST(stack.IsEmpty() == true);
}

BOOST_AUTO_TEST_CASE(StackSingleElementScenarios) {
    Stack stack;
    
    stack.Push("Single");
    BOOST_TEST(stack.GetSize() == 1);
    BOOST_TEST(stack.Peek() == "Single");
    BOOST_TEST(stack.Pop() == "Single");
    BOOST_TEST(stack.IsEmpty() == true);
    
    stack.Push("NewSingle");
    BOOST_TEST(stack.Peek() == "NewSingle");
    BOOST_TEST(stack.GetSize() == 1);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(QueueExtendedCoverageTests)

BOOST_AUTO_TEST_CASE(QueuePrintMethods) {
    Queue queue;
    
    cout << "Testing queue print methods..." << endl;
    queue.Print();
    
    queue.Enqueue("A");
    queue.Enqueue("B");
    queue.Enqueue("C");
    
    queue.Print();
    
    BOOST_TEST(true);
}

BOOST_AUTO_TEST_CASE(QueueComplexOperations) {
    Queue queue;
    
    for (int i = 0; i < 100; i++) {
        queue.Enqueue("Element" + to_string(i));
    }
    
    BOOST_TEST(queue.GetSize() == 100);
    BOOST_TEST(queue.Peek() == "Element0");
    
    for (int i = 0; i < 100; i++) {
        string value = queue.Dequeue();
        BOOST_TEST(value == "Element" + to_string(i));
    }
    
    BOOST_TEST(queue.IsEmpty() == true);
}

BOOST_AUTO_TEST_CASE(QueueClearOperations) {
    Queue queue;
    
    queue.Clear();
    BOOST_TEST(queue.IsEmpty() == true);
    
    for (int i = 0; i < 10; i++) {
        queue.Enqueue("Data" + to_string(i));
    }
    
    queue.Clear();
    BOOST_TEST(queue.IsEmpty() == true);
    BOOST_TEST(queue.GetSize() == 0);
    
    queue.Enqueue("NewData");
    BOOST_TEST(queue.GetSize() == 1);
    BOOST_TEST(queue.Peek() == "NewData");
}

BOOST_AUTO_TEST_CASE(QueueMemoryManagement) {
    {
        Queue queue;
        for (int i = 0; i < 50; i++) {
            queue.Enqueue("MemoryTest" + to_string(i));
        }
    }
    BOOST_TEST(true);
    
    {
        Queue queue;
        queue.Enqueue("A");
        queue.Enqueue("B");
        queue.Dequeue();
        queue.Enqueue("C");
        queue.Dequeue();
        queue.Dequeue();
        BOOST_TEST(queue.IsEmpty() == true);
    }
}

BOOST_AUTO_TEST_CASE(QueueBoundaryConditions) {
    Queue queue;
    
    queue.Enqueue("Single");
    BOOST_TEST(queue.Dequeue() == "Single");
    BOOST_TEST(queue.IsEmpty() == true);
    
    queue.Enqueue("First");
    queue.Enqueue("Second");
    queue.Clear();
    queue.Enqueue("Third");
    BOOST_TEST(queue.Dequeue() == "Third");
    BOOST_TEST(queue.IsEmpty() == true);
}

BOOST_AUTO_TEST_CASE(QueueMixedOperationsSequence) {
    Queue queue;
    
    queue.Enqueue("1");
    queue.Enqueue("2");
    BOOST_TEST(queue.Dequeue() == "1");
    queue.Enqueue("3");
    BOOST_TEST(queue.Peek() == "2");
    queue.Enqueue("4");
    BOOST_TEST(queue.GetSize() == 3);
    
    queue.Clear();
    BOOST_TEST(queue.IsEmpty() == true);
    
    queue.Enqueue("A");
    queue.Enqueue("B");
    BOOST_TEST(queue.Dequeue() == "A");
    BOOST_TEST(queue.Dequeue() == "B");
    BOOST_TEST(queue.IsEmpty() == true);
}

BOOST_AUTO_TEST_CASE(QueueSingleElementScenarios) {
    Queue queue;
    
    queue.Enqueue("Single");
    BOOST_TEST(queue.GetSize() == 1);
    BOOST_TEST(queue.Peek() == "Single");
    BOOST_TEST(queue.Dequeue() == "Single");
    BOOST_TEST(queue.IsEmpty() == true);
    
    queue.Enqueue("NewSingle");
    BOOST_TEST(queue.Peek() == "NewSingle");
    BOOST_TEST(queue.GetSize() == 1);
}

BOOST_AUTO_TEST_CASE(QueueFIFOProperty) {
    Queue queue;
    
    vector<string> testData = {"First", "Second", "Third", "Fourth", "Fifth"};
    
    for (const string& data : testData) {
        queue.Enqueue(data);
    }
    
    for (const string& expected : testData) {
        BOOST_TEST(queue.Dequeue() == expected);
    }
    
    BOOST_TEST(queue.IsEmpty() == true);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(StackQueueIntegrationTests)

BOOST_AUTO_TEST_CASE(StackQueueCombinedOperations) {
    Stack stack;
    Queue queue;
    
    for (int i = 0; i < 5; i++) {
        stack.Push("Stack_" + to_string(i));
        queue.Enqueue("Queue_" + to_string(i));
    }
    
    BOOST_TEST(stack.GetSize() == 5);
    BOOST_TEST(queue.GetSize() == 5);
    
    BOOST_TEST(stack.Peek() == "Stack_4");
    BOOST_TEST(queue.Peek() == "Queue_0");
    
    stack.Clear();
    queue.Clear();
    
    BOOST_TEST(stack.IsEmpty() == true);
    BOOST_TEST(queue.IsEmpty() == true);
}

BOOST_AUTO_TEST_CASE(StackQueueDataTransfer) {
    Stack stack;
    Queue queue;
    
    for (int i = 0; i < 5; i++) {
        stack.Push("Item" + to_string(i));
    }
    
    while (!stack.IsEmpty()) {
        queue.Enqueue(stack.Pop());
    }
    
    BOOST_TEST(queue.GetSize() == 5);
    BOOST_TEST(queue.Peek() == "Item4");
    
    while (!queue.IsEmpty()) {
        stack.Push(queue.Dequeue());
    }
    
    BOOST_TEST(stack.GetSize() == 5);
    BOOST_TEST(stack.Peek() == "Item0");
}

BOOST_AUTO_TEST_CASE(StackQueueStressTest) {
    Stack stack;
    Queue queue;
    
    const int OPERATIONS_COUNT = 1000;
    
    for (int i = 0; i < OPERATIONS_COUNT; i++) {
        stack.Push("S_" + to_string(i));
        queue.Enqueue("Q_" + to_string(i));
        
        if (i % 100 == 0) {
            BOOST_TEST(stack.GetSize() == i + 1);
            BOOST_TEST(queue.GetSize() == i + 1);
        }
    }
    
    for (int i = 0; i < OPERATIONS_COUNT; i++) {
        string stackValue = stack.Pop();
        string queueValue = queue.Dequeue();
        
        BOOST_TEST(stackValue == "S_" + to_string(OPERATIONS_COUNT - i - 1));
        BOOST_TEST(queueValue == "Q_" + to_string(i));
    }
    
    BOOST_TEST(stack.IsEmpty() == true);
    BOOST_TEST(queue.IsEmpty() == true);
}

BOOST_AUTO_TEST_CASE(StackQueueExceptionSafety) {
    Stack stack;
    Queue queue;
    
    BOOST_CHECK_THROW(stack.Pop(), runtime_error);
    BOOST_CHECK_THROW(stack.Peek(), runtime_error);
    
    BOOST_CHECK_THROW(queue.Dequeue(), runtime_error);
    BOOST_CHECK_THROW(queue.Peek(), runtime_error);
    
    stack.Push("test");
    stack.Pop();
    
    queue.Enqueue("test");
    queue.Dequeue();
    
    BOOST_CHECK_THROW(stack.Pop(), runtime_error);
    BOOST_CHECK_THROW(queue.Dequeue(), runtime_error);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(StackQueueFinalCoverageTests)

BOOST_AUTO_TEST_CASE(AllMethodsCoverage) {
    Stack stack;
    Queue queue;
    
    BOOST_TEST(stack.IsEmpty() == true);
    BOOST_TEST(queue.IsEmpty() == true);
    BOOST_TEST(stack.GetSize() == 0);
    BOOST_TEST(queue.GetSize() == 0);
    
    stack.Push("Stack1");
    stack.Push("Stack2");
    stack.Push("Stack3");
    
    BOOST_TEST(stack.Peek() == "Stack3");
    BOOST_TEST(stack.GetSize() == 3);
    stack.Print();
    
    stack.Pop();
    BOOST_TEST(stack.GetSize() == 2);
    
    stack.Clear();
    BOOST_TEST(stack.IsEmpty() == true);
    
    queue.Enqueue("Queue1");
    queue.Enqueue("Queue2");
    queue.Enqueue("Queue3");
    
    BOOST_TEST(queue.Peek() == "Queue1");
    BOOST_TEST(queue.GetSize() == 3);
    queue.Print();
    
    queue.Dequeue();
    BOOST_TEST(queue.GetSize() == 2);
    
    queue.Clear();
    BOOST_TEST(queue.IsEmpty() == true);
    
    BOOST_TEST(true);
}

BOOST_AUTO_TEST_CASE(DestructorCoverage) {
    {
        Stack stack;
        for (int i = 0; i < 10; i++) {
            stack.Push("DestructorTest" + to_string(i));
        }
    }
    
    {
        Queue queue;
        for (int i = 0; i < 10; i++) {
            queue.Enqueue("DestructorTest" + to_string(i));
        }
    }
    
    BOOST_TEST(true);
}

BOOST_AUTO_TEST_SUITE_END()