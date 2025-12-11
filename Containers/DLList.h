#ifndef DLLIST_H
#define DLLIST_H

#include <string>
using namespace std;

struct DLNode {
    DLNode* prev;
    DLNode* next;
    string value;

    DLNode(string val) : prev(nullptr), next(nullptr), value(val) {}
    DLNode() : prev(nullptr), next(nullptr), value("") {}
};

class DLList {
private:
    DLNode* head;
    DLNode* tail;
    int size;

public:
    // Конструктор и деструктор
    DLList();
    ~DLList();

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
    DLNode* FindByValue(string value);
    DLNode* GetHead();
    DLNode* GetTail();
    
    // Информация
    bool IsEmpty() const;
    int GetSize() const;

    // Вывод
    void PrintForward();
    void PrintBackward();
    void PrintDetailed();

    // Очистка
    void Clear();
    void Destroy();
#if !DISABLE_SERIALIZATION
    bool DeserializeText(const string& filename);
    bool SerializeText(const string& filename) const;
    bool DeserializeBinary(const string& filename);
    bool SerializeBinary(const string& filename) const;
#endif
};

// Вспомогательные функции
DLNode* CreateDLNode(string value);

#endif