#ifndef QUEUE_H
#define QUEUE_H

#include <string>
using namespace std;

struct QueueNode {
    string data;
    QueueNode* next;
    
    QueueNode(string val) : data(val), next(nullptr) {}
    QueueNode() : data(""), next(nullptr) {}
};

class Queue {
private:
    QueueNode* front;
    QueueNode* rear;
    int size;

public:
    // Конструктор и деструктор
    Queue();
    ~Queue();

    // Основные операции
    void Enqueue(string value);
    string Dequeue();
    string Peek() const;
    
    // Информация
    bool IsEmpty() const;
    int GetSize() const;
    
    // Вывод и очистка
    void Print() const;
    void Clear();
#if !DISABLE_SERIALIZATION
    bool SerializeText(const string& filename) const;
    bool DeserializeText(const string& filename);
    bool SerializeBinary(const string& filename) const;
    bool DeserializeBinary(const string& filename);
#endif
};

#endif