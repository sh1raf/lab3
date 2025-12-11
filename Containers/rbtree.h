#ifndef RBTREE_H
#define RBTREE_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

typedef enum { RED, BLACK } Color;

typedef struct RBTreeNode {
    int data;
    Color color;
    struct RBTreeNode* left;
    struct RBTreeNode* right;
    struct RBTreeNode* parent;
    
    // Конструктор для удобства
    RBTreeNode(int val = 0) : data(val), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
} RBTreeNode;

class RBTree {
private:
    RBTreeNode* root;
    RBTreeNode* nil;

public:
    // Конструкторы и деструктор
    RBTree();
    ~RBTree();

    // Основные операции
    void Insert(int value);
    void Delete(int value);
    bool Find(int value) const;
    void Clear();
    
    // Информация
    bool IsEmpty() const;
    int GetHeight() const;
    int GetBlackHeight() const;
    
    // Обходы
    typedef void (*RBCallback)(int value, void* context);
    void InOrder(RBCallback callback, void* context = nullptr) const;
    void PreOrder(RBCallback callback, void* context = nullptr) const;
    void PostOrder(RBCallback callback, void* context = nullptr) const;
    
    // Вывод
    void Print() const;
#if !DISABLE_SERIALIZATION
    bool SerializeBinary(const string& filename) const;
    bool DeserializeBinary(const string& filename);
    bool SerializeText(const string& filename) const;
    bool DeserializeText(const string& filename);
#endif

private:
    // Вспомогательные методы
    void initializeNil();
    void leftRotate(RBTreeNode* x);
    void rightRotate(RBTreeNode* y);
    void insertFixup(RBTreeNode* z);
    void deleteFixup(RBTreeNode* x);
    void transplant(RBTreeNode* u, RBTreeNode* v);
    RBTreeNode* findMin(RBTreeNode* node) const;
    RBTreeNode* findNode(int value) const;
    
    // Рекурсивные помощники
    void destroySubtree(RBTreeNode* node);
    void inOrderHelper(RBTreeNode* node, RBCallback callback, void* context) const;
    void preOrderHelper(RBTreeNode* node, RBCallback callback, void* context) const;
    void postOrderHelper(RBTreeNode* node, RBCallback callback, void* context) const;
    int getHeightHelper(RBTreeNode* node) const;
    int getBlackHeightHelper(RBTreeNode* node) const;
    void printTreeNode(RBTreeNode* node, bool isLeft, const std::string& prefix) const;
    void collectPreOrder(RBTreeNode* node, vector<pair<int, Color>>& data) const;

};

#endif