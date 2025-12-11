#include <iostream>
#include <sstream>
#include "set.h"

using namespace std;

Set::Set() {
    tree = createRBTree();
}

Set::Set(const Set& other) {
    tree = createRBTree();
    // Копируем элементы из другого множества
    struct CopyContext {
        RBTree* targetTree;
    } context = {tree};
    
    auto copyCallback = [](int value, void* ctx) {
        CopyContext* copyCtx = static_cast<CopyContext*>(ctx);
        insertRBTree(copyCtx->targetTree, value);
    };
    
    rbInOrder(other.tree, other.tree->root, copyCallback, &context);
}

Set::~Set() {
    destroyRBTree(tree);
}

void Set::Insert(int value) {
    if (!Find(value)) {
        insertRBTree(tree, value);
    }
}

void Set::Erase(int value) {
    try {
        deleteRBTree(tree, value);
    } catch (const runtime_error& e) {
        // Элемент не найден, ничего не делаем
    }
}

bool Set::Find(int value) const {
    RBTreeNode* node = findRBTree(tree, value);
    return node != tree->nil;
}

void Set::Clear() {
    destroyRBTree(tree);
    tree = createRBTree();
}

bool Set::IsEmpty() const {
    return tree->root == tree->nil;
}

int Set::GetSize() const {
    SizeCountContext ctx = {0};
    auto callback = [](int value, void* context) {
        SizeCountContext* ctx = static_cast<SizeCountContext*>(context);
        ctx->count++;
    };
    rbInOrder(tree, tree->root, callback, &ctx);
    return ctx.count;
}

void Set::AddToResultCallback(int value, void* context) {
    OperationContext* ctx = static_cast<OperationContext*>(context);
    ctx->result->Insert(value);
}

void Set::AddToIntersectionCallback(int value, void* context) {
    OperationContext* ctx = static_cast<OperationContext*>(context);
    if (ctx->otherSet->Find(value)) {
        ctx->result->Insert(value);
    }
}

void Set::AddToDifferenceCallback(int value, void* context) {
    OperationContext* ctx = static_cast<OperationContext*>(context);
    if (!ctx->otherSet->Find(value)) {
        ctx->result->Insert(value);
    }
}

void Set::CheckSubsetCallback(int value, void* context) {
    SubsetCheckContext* ctx = static_cast<SubsetCheckContext*>(context);
    if (!ctx->superset->Find(value)) {
        ctx->isSubset = false;
    }
}

void Set::CountSizeCallback(int value, void* context) {
    SizeCountContext* ctx = static_cast<SizeCountContext*>(context);
    ctx->count++;
}

void Set::PrintCallback(int value, void* context) {
    PrintContext* ctx = static_cast<PrintContext*>(context);
    if (!ctx->first) {
        *(ctx->ss) << ", ";
    }
    *(ctx->ss) << value;
    ctx->first = false;
}

Set Set::Union(const Set& other) const {
    Set result;
    OperationContext ctx = {&result, &other};
    
    // Добавляем все элементы из текущего множества
    rbInOrder(tree, tree->root, AddToResultCallback, &ctx);
    
    // Добавляем все элементы из другого множества
    OperationContext ctx2 = {&result, this};
    rbInOrder(other.tree, other.tree->root, AddToResultCallback, &ctx2);
    
    return result;
}

Set Set::Intersection(const Set& other) const {
    Set result;
    OperationContext ctx = {&result, &other};
    
    rbInOrder(tree, tree->root, AddToIntersectionCallback, &ctx);
    return result;
}

Set Set::Difference(const Set& other) const {
    Set result;
    OperationContext ctx = {&result, &other};
    
    rbInOrder(tree, tree->root, AddToDifferenceCallback, &ctx);
    return result;
}

bool Set::IsSubset(const Set& other) const {
    SubsetCheckContext ctx = {&other, true};
    rbInOrder(tree, tree->root, CheckSubsetCallback, &ctx);
    return ctx.isSubset;
}

void Set::Print() const {
    stringstream ss;
    PrintContext ctx = {&ss, true};
    
    ss << "{ ";
    rbInOrder(tree, tree->root, PrintCallback, &ctx);
    ss << " }";
    
    cout << ss.str() << endl;
}

Set& Set::operator=(const Set& other) {
    if (this != &other) {
        Clear();
        // Копируем элементы из другого множества
        struct CopyContext {
            RBTree* targetTree;
        } context = {tree};
        
        auto copyCallback = [](int value, void* ctx) {
            CopyContext* copyCtx = static_cast<CopyContext*>(ctx);
            insertRBTree(copyCtx->targetTree, value);
        };
        
        rbInOrder(other.tree, other.tree->root, copyCallback, &context);
    }
    return *this;
}

bool Set::operator==(const Set& other) const {
    if (GetSize() != other.GetSize()) {
        return false;
    }
    
    struct EqualityContext {
        const Set* otherSet;
        bool isEqual;
    } ctx = {&other, true};
    
    auto equalityCallback = [](int value, void* context) {
        EqualityContext* eqCtx = static_cast<EqualityContext*>(context);
        if (!eqCtx->otherSet->Find(value)) {
            eqCtx->isEqual = false;
        }
    };
    
    rbInOrder(tree, tree->root, equalityCallback, &ctx);
    return ctx.isEqual;
}

bool Set::operator!=(const Set& other) const {
    return !(*this == other);
}