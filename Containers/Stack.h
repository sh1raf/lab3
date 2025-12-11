#ifndef STACK_H
#define STACK_H

#include <string>
using namespace std;

struct StackNode {
    string data;
    StackNode* next;
    
    StackNode(string val) : data(val), next(nullptr) {}
    StackNode() : data(""), next(nullptr) {}
};

class Stack {
private:
    StackNode* top;
    int size;

public:
    // Конструктор и деструктор
    Stack();
    ~Stack();

    // Основные операции
    void Push(string value);
    string Pop();
    string Peek() const;
    
    // Информация
    bool IsEmpty() const;
    int GetSize() const;
#if !DISABLE_SERIALIZATION
    bool SerializeBinary(const string& filename) const;
    bool DeserializeBinary(const string& filename);
    bool SerializeText(const string& filename) const;
    bool DeserializeText(const string& filename);
#endif
    // Вывод и очистка
    void Print() const;
    void Clear();
};

#endif