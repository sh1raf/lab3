#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include <string>
using namespace std;

class DynamicArray {
private:
    string* data;
    int capacity;
    int size;

public:
    // Конструкторы и деструктор
    DynamicArray(int initial_capacity = 10);
    DynamicArray(const DynamicArray& other); // Конструктор копирования
    ~DynamicArray();

    // Оператор присваивания
    DynamicArray& operator=(const DynamicArray& other);

    // Основные операции
    void Append(string value);
    void Insert(int index, string value);
    void RemoveAt(int index);
    string GetAt(int index) const;
    void SetAt(int index, string value);
    
    // Поиск
    int Find(string value) const;
    bool Contains(string value) const;
    
    // Информация
    bool IsEmpty() const;
    int GetSize() const;
    int GetCapacity() const;
    
    // Вывод
    void Print() const;

    // Операторы доступа
    string& operator[](int index);
    const string& operator[](int index) const;
#if !DISABLE_SERIALIZATION
    bool SerializeBinary(const string& filename) const;
    bool DeserializeBinary(const string& filename);
    bool SerializeText(const string& filename) const;
    bool DeserializeText(const string& filename);
#endif
private:
    void Resize();
    void CheckIndex(int index) const;
};

#endif