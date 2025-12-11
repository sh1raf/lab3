#define BOOST_TEST_MODULE RBTreeExtendedTests
#include <boost/test/included/unit_test.hpp>
#include "../Containers/rbtree.h"

using namespace std;

BOOST_AUTO_TEST_SUITE(RBTreeExtendedCoverageTests)

bool verifyRBProperties(RBTree& tree) {
    return tree.GetHeight() >= 0 && tree.GetBlackHeight() >= 0;
}

BOOST_AUTO_TEST_CASE(RBTreeEmptyOperations) {
    RBTree tree;
    
    BOOST_TEST(tree.IsEmpty() == true);
    BOOST_TEST(tree.GetHeight() == 0);
    BOOST_TEST(tree.GetBlackHeight() == 0);
    BOOST_TEST(tree.Find(42) == false);
    
    BOOST_CHECK_THROW(tree.Delete(42), runtime_error);
    
    vector<int> result;
    auto callback = [](int value, void* context) {
        vector<int>* result = static_cast<vector<int>*>(context);
        result->push_back(value);
    };
    
    tree.InOrder(callback, &result);
    BOOST_TEST(result.empty() == true);
    
    result.clear();
    tree.PreOrder(callback, &result);
    BOOST_TEST(result.empty() == true);
    
    result.clear();
    tree.PostOrder(callback, &result);
    BOOST_TEST(result.empty() == true);
}

BOOST_AUTO_TEST_CASE(RBTreeSingleElement) {
    RBTree tree;
    
    tree.Insert(42);
    BOOST_TEST(tree.IsEmpty() == false);
    BOOST_TEST(tree.Find(42) == true);
    BOOST_TEST(tree.GetHeight() == 1);
    BOOST_TEST(tree.GetBlackHeight() >= 0);
    
    vector<int> result;
    auto callback = [](int value, void* context) {
        vector<int>* result = static_cast<vector<int>*>(context);
        result->push_back(value);
    };
    
    tree.InOrder(callback, &result);
    BOOST_TEST(result.size() == 1);
    BOOST_TEST(result[0] == 42);
    
    result.clear();
    tree.PreOrder(callback, &result);
    BOOST_TEST(result.size() == 1);
    BOOST_TEST(result[0] == 42);
    
    result.clear();
    tree.PostOrder(callback, &result);
    BOOST_TEST(result.size() == 1);
    BOOST_TEST(result[0] == 42);
    
    tree.Delete(42);
    BOOST_TEST(tree.IsEmpty() == true);
    BOOST_TEST(tree.Find(42) == false);
}

BOOST_AUTO_TEST_CASE(RBTreeDuplicateInsertion) {
    RBTree tree;
    
    tree.Insert(50);
    tree.Insert(50);
    tree.Insert(50);
    
    BOOST_TEST(tree.Find(50) == true);
    
    tree.Delete(50);
    BOOST_TEST(tree.Find(50) == true);
    
    tree.Delete(50);
    BOOST_TEST(tree.Find(50) == true);
    
    tree.Delete(50);
    BOOST_TEST(tree.Find(50) == false);
    BOOST_TEST(tree.IsEmpty() == true);
}

BOOST_AUTO_TEST_CASE(RBTreeLeftSkewed) {
    RBTree tree;
    
    for (int i = 10; i >= 1; i--) {
        tree.Insert(i);
    }
    
    BOOST_TEST(tree.IsEmpty() == false);
    BOOST_TEST(tree.GetHeight() > 0);
    
    for (int i = 1; i <= 10; i++) {
        BOOST_TEST(tree.Find(i) == true);
    }
    
    vector<int> result;
    auto callback = [](int value, void* context) {
        vector<int>* result = static_cast<vector<int>*>(context);
        result->push_back(value);
    };
    
    tree.InOrder(callback, &result);
    BOOST_TEST(result.size() == 10);
    
    for (size_t i = 1; i < result.size(); i++) {
        BOOST_TEST(result[i] > result[i-1]);
    }
}

BOOST_AUTO_TEST_CASE(RBTreeRightSkewed) {
    RBTree tree;
    
    for (int i = 1; i <= 10; i++) {
        tree.Insert(i);
    }
    
    BOOST_TEST(tree.IsEmpty() == false);
    BOOST_TEST(tree.GetHeight() > 0);
    
    for (int i = 1; i <= 10; i++) {
        BOOST_TEST(tree.Find(i) == true);
    }
}

BOOST_AUTO_TEST_CASE(RBTreeRandomInsertions) {
    RBTree tree;
    
    vector<int> values = {55, 30, 75, 20, 40, 60, 80, 10, 25, 35, 45, 65, 85};
    
    for (int val : values) {
        tree.Insert(val);
    }
    
    BOOST_TEST(tree.IsEmpty() == false);
    
    for (int val : values) {
        BOOST_TEST(tree.Find(val) == true);
    }
    
    BOOST_TEST(tree.Find(100) == false);
    BOOST_TEST(tree.Find(5) == false);
}

BOOST_AUTO_TEST_CASE(RBTreeComplexDeletions) {
    RBTree tree;
    
    vector<int> values = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45, 55, 65, 75, 85};
    for (int val : values) {
        tree.Insert(val);
    }
    
    tree.Delete(50);
    BOOST_TEST(tree.Find(50) == false);
    
    tree.Delete(30);
    BOOST_TEST(tree.Find(30) == false);
    
    tree.Delete(10);
    BOOST_TEST(tree.Find(10) == false);
    
    tree.Delete(70);
    BOOST_TEST(tree.Find(70) == false);
    
    for (int val : {20, 40, 60, 80, 25, 35, 45, 55, 65, 75, 85}) {
        BOOST_TEST(tree.Find(val) == true);
    }
}

BOOST_AUTO_TEST_CASE(RBTreeDeleteAllElements) {
    RBTree tree;
    
    vector<int> values = {50, 30, 70, 20, 40, 60, 80};
    for (int val : values) {
        tree.Insert(val);
    }
    
    vector<int> deleteOrder = {50, 30, 20, 40, 70, 60, 80};
    
    for (int val : deleteOrder) {
        BOOST_TEST(tree.Find(val) == true);
        tree.Delete(val);
        BOOST_TEST(tree.Find(val) == false);
    }
    
    BOOST_TEST(tree.IsEmpty() == true);
}

BOOST_AUTO_TEST_CASE(RBTreeHeightProperties) {
    RBTree tree;
    
    for (int i = 1; i <= 31; i++) {
        tree.Insert(i);
    }
    
    int height = tree.GetHeight();
    int blackHeight = tree.GetBlackHeight();
    
    BOOST_TEST(height <= 10);
    BOOST_TEST(blackHeight > 0);
    BOOST_TEST(blackHeight <= height);
}

BOOST_AUTO_TEST_CASE(RBTreeTraversalOrders) {
    RBTree tree;
    
    tree.Insert(50);
    tree.Insert(30);
    tree.Insert(70);
    tree.Insert(20);
    tree.Insert(40);
    tree.Insert(60);
    tree.Insert(80);
    
    vector<int> inOrderResult, preOrderResult, postOrderResult;
    
    auto callback = [](int value, void* context) {
        vector<int>* result = static_cast<vector<int>*>(context);
        result->push_back(value);
    };
    
    tree.InOrder(callback, &inOrderResult);
    tree.PreOrder(callback, &preOrderResult);
    tree.PostOrder(callback, &postOrderResult);
    
    BOOST_TEST(inOrderResult.size() == 7);
    for (size_t i = 1; i < inOrderResult.size(); i++) {
        BOOST_TEST(inOrderResult[i] > inOrderResult[i-1]);
    }
    
    BOOST_TEST(preOrderResult.size() == 7);
    BOOST_TEST(postOrderResult.size() == 7);
    
    int inOrderSum = 0, preOrderSum = 0, postOrderSum = 0;
    for (int val : inOrderResult) inOrderSum += val;
    for (int val : preOrderResult) preOrderSum += val;
    for (int val : postOrderResult) postOrderSum += val;
    
    BOOST_TEST(inOrderSum == preOrderSum);
    BOOST_TEST(preOrderSum == postOrderSum);
}

BOOST_AUTO_TEST_CASE(RBTreeClearOperations) {
    RBTree tree;
    
    tree.Clear();
    BOOST_TEST(tree.IsEmpty() == true);
    
    for (int i = 0; i < 20; i++) {
        tree.Insert(i * 10);
    }
    
    BOOST_TEST(tree.IsEmpty() == false);
    
    tree.Clear();
    BOOST_TEST(tree.IsEmpty() == true);
    BOOST_TEST(tree.GetHeight() == 0);
    
    tree.Insert(100);
    BOOST_TEST(tree.Find(100) == true);
    BOOST_TEST(tree.IsEmpty() == false);
}

BOOST_AUTO_TEST_CASE(RBTreePrintMethods) {
    RBTree tree;
    
    cout << "Empty tree:" << endl;
    tree.Print();
    
    tree.Insert(42);
    cout << "Single element tree:" << endl;
    tree.Print();
    
    tree.Insert(30);
    tree.Insert(70);
    tree.Insert(20);
    tree.Insert(40);
    tree.Insert(60);
    tree.Insert(80);
    
    cout << "Complex tree:" << endl;
    tree.Print();
    
    BOOST_TEST(true);
}

BOOST_AUTO_TEST_CASE(RBTreeStressTest) {
    RBTree tree;
    
    const int COUNT = 100;
    
    for (int i = 0; i < COUNT; i++) {
        tree.Insert(i);
    }
    
    BOOST_TEST(tree.IsEmpty() == false);
    
    for (int i = 0; i < COUNT; i++) {
        BOOST_TEST(tree.Find(i) == true);
    }
    
    for (int i = 0; i < COUNT; i += 2) {
        tree.Delete(i);
    }
    
    for (int i = 0; i < COUNT; i++) {
        if (i % 2 == 0) {
            BOOST_TEST(tree.Find(i) == false);
        } else {
            BOOST_TEST(tree.Find(i) == true);
        }
    }
    
    for (int i = COUNT; i < COUNT * 2; i++) {
        tree.Insert(i);
    }
    
    BOOST_TEST(tree.IsEmpty() == false);
    BOOST_TEST(tree.GetHeight() > 0);
}

BOOST_AUTO_TEST_CASE(RBTreeMixedOperations) {
    RBTree tree;

    for (int i = 0; i < 50; i++) {
        tree.Insert(i);
    }
    
    for (int i = 0; i < 50; i += 2) {
        tree.Delete(i);
    }
    
    BOOST_TEST(tree.IsEmpty() == false);
    
    for (int i = 0; i < 50; i++) {
        if (i % 2 == 0) {
            BOOST_TEST(tree.Find(i) == false);
        } else {
            BOOST_TEST(tree.Find(i) == true);
        }
    }
    
    for (int i = 0; i < 50; i += 2) {
        tree.Insert(i);
    }
    
    for (int i = 0; i < 50; i++) {
        BOOST_TEST(tree.Find(i) == true);
    }
}

BOOST_AUTO_TEST_CASE(RBTreeMemoryManagement) {
    {
        RBTree tree;
        for (int i = 0; i < 100; i++) {
            tree.Insert(i * 5);
        }
        
        for (int i = 0; i < 50; i++) {
            tree.Delete(i * 5);
        }
        
        for (int i = 100; i < 150; i++) {
            tree.Insert(i * 5);
        }
    }
    
    BOOST_TEST(true);
}

BOOST_AUTO_TEST_SUITE_END()

BOOST_AUTO_TEST_SUITE(RBTreePropertyTests)

BOOST_AUTO_TEST_CASE(RBTreeBlackHeightConsistency) {
    RBTree tree;
    
    vector<int> values = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45};
    
    for (int val : values) {
        tree.Insert(val);
    }
    
    int initialBlackHeight = tree.GetBlackHeight();
    BOOST_TEST(initialBlackHeight > 0);
    
    tree.Delete(50);
    tree.Delete(30);
    
    int newBlackHeight = tree.GetBlackHeight();
    BOOST_TEST(newBlackHeight > 0);
    
    tree.Insert(90);
    tree.Insert(15);
    
    int finalBlackHeight = tree.GetBlackHeight();
    BOOST_TEST(finalBlackHeight > 0);
}

BOOST_AUTO_TEST_CASE(RBTreeBalanceProperty) {
    RBTree tree;
    
    const int COUNT = 63;
    
    for (int i = 0; i < COUNT; i++) {
        tree.Insert(i);
    }
    
    int height = tree.GetHeight();
    
    BOOST_TEST(height <= 12);
    
    for (int i = 0; i < COUNT; i++) {
        BOOST_TEST(tree.Find(i) == true);
    }
}

BOOST_AUTO_TEST_SUITE_END()