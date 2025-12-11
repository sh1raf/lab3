#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <fstream>
#include <cstring>
#include <vector>
#include <utility>
#include "rbtree.h"
using namespace std;

RBTree::RBTree() {
    initializeNil();
    root = nil;
}

RBTree::~RBTree() {
    Clear();
    delete nil;
}

void RBTree::initializeNil() {
    nil = new RBTreeNode(0);
    nil->color = BLACK;
    nil->left = nil;
    nil->right = nil;
    nil->parent = nil;
}

void RBTree::Clear() {
    destroySubtree(root);
    root = nil;
}

void RBTree::destroySubtree(RBTreeNode* node) {
    if (node != nil) {
        destroySubtree(node->left);
        destroySubtree(node->right);
        delete node;
    }
}

void RBTree::leftRotate(RBTreeNode* x) {
    RBTreeNode* y = x->right;
    x->right = y->left;
    
    if (y->left != nil) {
        y->left->parent = x;
    }
    
    y->parent = x->parent;
    
    if (x->parent == nil) {
        root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    
    y->left = x;
    x->parent = y;
}

void RBTree::rightRotate(RBTreeNode* y) {
    RBTreeNode* x = y->left;
    y->left = x->right;
    
    if (x->right != nil) {
        x->right->parent = y;
    }
    
    x->parent = y->parent;
    
    if (y->parent == nil) {
        root = x;
    } else if (y == y->parent->left) {
        y->parent->left = x;
    } else {
        y->parent->right = x;
    }
    
    x->right = y;
    y->parent = x;
}

void RBTree::insertFixup(RBTreeNode* z) {
    while (z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            RBTreeNode* y = z->parent->parent->right;
            
            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) {
                    z = z->parent;
                    leftRotate(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rightRotate(z->parent->parent);
            }
        } else {
            RBTreeNode* y = z->parent->parent->left;
            
            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rightRotate(z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                leftRotate(z->parent->parent);
            }
        }
    }
    root->color = BLACK;
}

void RBTree::Insert(int value) {
    RBTreeNode* z = new RBTreeNode(value);
    z->color = RED;
    z->left = nil;
    z->right = nil;
    z->parent = nil;
    
    RBTreeNode* y = nil;
    RBTreeNode* x = root;
    
    while (x != nil) {
        y = x;
        if (z->data < x->data) {
            x = x->left;
        } else {
            x = x->right;
        }
    }
    
    z->parent = y;
    
    if (y == nil) {
        root = z;
    } else if (z->data < y->data) {
        y->left = z;
    } else {
        y->right = z;
    }
    
    insertFixup(z);
}

RBTreeNode* RBTree::findNode(int value) const {
    RBTreeNode* current = root;
    
    while (current != nil && current->data != value) {
        if (value < current->data) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    
    return current;
}

bool RBTree::Find(int value) const {
    RBTreeNode* node = findNode(value);
    return node != nil;
}

RBTreeNode* RBTree::findMin(RBTreeNode* node) const {
    if (node == nil) {
        return nil;
    }
    
    RBTreeNode* current = node;
    while (current->left != nil) {
        current = current->left;
    }
    return current;
}

void RBTree::transplant(RBTreeNode* u, RBTreeNode* v) {
    if (u->parent == nil) {
        root = v;
    } else if (u == u->parent->left) {
        u->parent->left = v;
    } else {
        u->parent->right = v;
    }
    v->parent = u->parent;
}

void RBTree::deleteFixup(RBTreeNode* x) {
    while (x != root && x->color == BLACK) {
        if (x == x->parent->left) {
            RBTreeNode* w = x->parent->right;
            
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                leftRotate(x->parent);
                w = x->parent->right;
            }
            
            if (w->left->color == BLACK && w->right->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->right->color == BLACK) {
                    w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(w);
                    w = x->parent->right;
                }
                
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;
                leftRotate(x->parent);
                x = root;
            }
        } else {
            RBTreeNode* w = x->parent->left;
            
            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rightRotate(x->parent);
                w = x->parent->left;
            }
            
            if (w->right->color == BLACK && w->left->color == BLACK) {
                w->color = RED;
                x = x->parent;
            } else {
                if (w->left->color == BLACK) {
                    w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(w);
                    w = x->parent->left;
                }
                
                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;
                rightRotate(x->parent);
                x = root;
            }
        }
    }
    x->color = BLACK;
}

void RBTree::Delete(int value) {
    RBTreeNode* z = findNode(value);
    if (z == nil) {
        throw runtime_error("Value not found in tree");
    }
    
    RBTreeNode* y = z;
    RBTreeNode* x = nil;
    Color y_original_color = y->color;
    
    if (z->left == nil) {
        x = z->right;
        transplant(z, z->right);
    } else if (z->right == nil) {
        x = z->left;
        transplant(z, z->left);
    } else {
        y = findMin(z->right);
        y_original_color = y->color;
        x = y->right;
        
        if (y->parent == z) {
            x->parent = y;
        } else {
            transplant(y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        
        transplant(z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }
    
    delete z;
    
    if (y_original_color == BLACK) {
        deleteFixup(x);
    }
}

bool RBTree::IsEmpty() const {
    return root == nil;
}

int RBTree::getHeightHelper(RBTreeNode* node) const {
    if (node == nil) {
        return 0;
    }
    
    int leftHeight = getHeightHelper(node->left);
    int rightHeight = getHeightHelper(node->right);
    
    return 1 + max(leftHeight, rightHeight);
}

int RBTree::GetHeight() const {
    return getHeightHelper(root);
}

int RBTree::getBlackHeightHelper(RBTreeNode* node) const {
    if (node == nil) {
        return 1;
    }
    
    int leftBlackHeight = getBlackHeightHelper(node->left);
    
    if (node->color == BLACK) {
        return leftBlackHeight + 1;
    }
    
    return leftBlackHeight;
}

int RBTree::GetBlackHeight() const {
    if (root == nil) {
        return 0;
    }
    return getBlackHeightHelper(root);
}

void RBTree::inOrderHelper(RBTreeNode* node, RBCallback callback, void* context) const {
    if (node != nil) {
        inOrderHelper(node->left, callback, context);
        callback(node->data, context);
        inOrderHelper(node->right, callback, context);
    }
}

void RBTree::preOrderHelper(RBTreeNode* node, RBCallback callback, void* context) const {
    if (node != nil) {
        callback(node->data, context);
        preOrderHelper(node->left, callback, context);
        preOrderHelper(node->right, callback, context);
    }
}

void RBTree::postOrderHelper(RBTreeNode* node, RBCallback callback, void* context) const {
    if (node != nil) {
        postOrderHelper(node->left, callback, context);
        postOrderHelper(node->right, callback, context);
        callback(node->data, context);
    }
}

void RBTree::InOrder(RBCallback callback, void* context) const {
    inOrderHelper(root, callback, context);
}

void RBTree::PreOrder(RBCallback callback, void* context) const {
    preOrderHelper(root, callback, context);
}

void RBTree::PostOrder(RBCallback callback, void* context) const {
    postOrderHelper(root, callback, context);
}

void RBTree::printTreeNode(RBTreeNode* node, bool isLeft, const string& prefix) const {
    if (node == nil) {
        return;
    }

    if (node->right != nil) {
        string newPrefix = prefix + (isLeft ? "│   " : "    ");
        printTreeNode(node->right, false, newPrefix);
    }

    cout << prefix;
    cout << (isLeft ? "└── " : "┌── ");
    cout << node->data << "[" << (node->color == BLACK ? "B" : "R") << "]" << endl;

    if (node->left != nil) {
        string newPrefix = prefix + (isLeft ? "    " : "│   ");
        printTreeNode(node->left, true, newPrefix);
    }
}

void RBTree::Print() const {
    if (root == nil) {
        cout << "Tree is empty" << endl;
        return;
    }

    cout << "RB Tree:" << endl;
    
    if (root->right != nil) {
        printTreeNode(root->right, false, "");
    }
    
    cout << root->data << "[" << (root->color == BLACK ? "B" : "R") << "]" << endl;
    
    if (root->left != nil) {
        printTreeNode(root->left, true, "");
    }
    
    cout << endl;
}
#if !DISABLE_SERIALIZATION
void RBTree::collectPreOrder(RBTreeNode* node, vector<pair<int, Color>>& data) const {
    if (node != nil) {
        data.push_back({node->data, node->color});
        collectPreOrder(node->left, data);
        collectPreOrder(node->right, data);
    }
}

// Бинарная сериализация
bool RBTree::SerializeBinary(const string& filename) const 
{
    ofstream file(filename, ios::binary);
    if (!file.is_open()) 
    {
        return false;
    }
    
    vector<pair<int, Color>> treeData;
    collectPreOrder(root, treeData);
    
    size_t count = treeData.size();
    file.write(reinterpret_cast<const char*>(&count), sizeof(count));
    
    for (const auto& item : treeData) 
    {
        file.write(reinterpret_cast<const char*>(&item.first), sizeof(item.first));
        file.write(reinterpret_cast<const char*>(&item.second), sizeof(item.second));
    }
    
    file.close();
    return true;
}

// Бинарная десериализация
bool RBTree::DeserializeBinary(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    Clear();
    
    size_t count;
    file.read(reinterpret_cast<char*>(&count), sizeof(count));
    
    for (size_t i = 0; i < count; i++) {
        int value;
        Color color;
        
        file.read(reinterpret_cast<char*>(&value), sizeof(value));
        file.read(reinterpret_cast<char*>(&color), sizeof(color));
        
        Insert(value);
        RBTreeNode* node = findNode(value);
        if (node != nil) {
            node->color = color;
        }
    }
    
    if (root != nil) {
        root->color = BLACK;
    }
    
    file.close();
    return true;
}

// Текстовая сериализация
bool RBTree::SerializeText(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    vector<pair<int, Color>> treeData;
    collectPreOrder(root, treeData);
    
    file << treeData.size() << endl;
    
    for (const auto& item : treeData) {
        file << item.first << " " << (item.second == RED ? "RED" : "BLACK") << endl;
    }
    
    file.close();
    return true;
}

// Текстовая десериализация
bool RBTree::DeserializeText(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    Clear();
    
    size_t count;
    file >> count;
    
    for (size_t i = 0; i < count; i++) {
        int value;
        string colorStr;
        
        file >> value >> colorStr;
        
        Color color = (colorStr == "RED") ? RED : BLACK;
        
        Insert(value);
        RBTreeNode* node = findNode(value);
        if (node != nil) {
            node->color = color;
        }
    }
    
    if (root != nil) {
        root->color = BLACK;
    }
    
    file.close();
    return true;
}
#endif