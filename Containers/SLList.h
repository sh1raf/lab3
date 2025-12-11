#ifndef SLLIST_H
#define SLLIST_H

#include <string>
using namespace std;

struct SLNode {
    string value;
    SLNode* next;
    
    SLNode(string val) : value(val), next(nullptr) {}
    SLNode() : value(""), next(nullptr) {}
};

class SLList {
private:
    SLNode* head;
    SLNode* tail;
    int size;

public:
    // Конструктор и деструктор
    SLList();
    ~SLList();

    // Добавление элементов
    void AddToHead(string value);
    void AddToTail(string value);
    void AddBefore(string target_value, string new_value);
    void AddAfter(string target_value, string new_value);

    // Удаление элементов
    void RemoveHead();
    void RemoveTail();
    void RemoveBefore(string target_value);
    void RemoveAfter(string target_value);
    void RemoveByValue(string value);

    // Поиск и доступ
    SLNode* FindByValue(string value);
    SLNode* GetHead();
    SLNode* GetTail();
    
    // Информация
    bool IsEmpty() const;
    int GetSize() const;
#if !DISABLE_SERIALIZATION
    bool SerializeBinary(const string& filename) const;
    bool DeserializeBinary(const string& filename);
    bool SerializeText(const string& filename) const;
    bool DeserializeText(const string& filename);
#endif

    // Вывод
    void PrintForward();
};

#endif