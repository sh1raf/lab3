#ifndef SET_H
#define SET_H

#include "rbtree.h"

class Set {
private:
    RBTree* tree;

public:
    // Конструкторы и деструктор
    Set();
    Set(const Set& other);
    ~Set();

    // Основные операции
    void Insert(int value);
    void Erase(int value);
    bool Find(int value) const;
    void Clear();
    
    // Информация
    bool IsEmpty() const;
    int GetSize() const;
    
    // Операции над множествами
    Set Union(const Set& other) const;
    Set Intersection(const Set& other) const;
    Set Difference(const Set& other) const;
    bool IsSubset(const Set& other) const;
    
    // Вывод
    void Print() const;

    // Операторы
    Set& operator=(const Set& other);
    bool operator==(const Set& other) const;
    bool operator!=(const Set& other) const;

private:
    // Вспомогательные структуры для callback-функций
    struct OperationContext {
        Set* result;
        const Set* otherSet;
    };

    struct SubsetCheckContext {
        const Set* superset;
        bool isSubset;
    };

    struct SizeCountContext {
        int count;
    };

    struct PrintContext {
        std::stringstream* ss;
        bool first;
    };

    // Callback-функции
    static void AddToResultCallback(int value, void* context);
    static void AddToIntersectionCallback(int value, void* context);
    static void AddToDifferenceCallback(int value, void* context);
    static void CheckSubsetCallback(int value, void* context);
    static void CountSizeCallback(int value, void* context);
    static void PrintCallback(int value, void* context);
};

#endif