#ifndef HASHTABLE_H
#define HASHTABLE_H
#define TABLE_SIZE 100
#define DISABLE_SERIALIZATION 1
#include <iostream>
#include <string>
#include "./Go/vector.h"

using namespace std;

template <typename keyT, typename valueT>
struct ChainNode 
{
    keyT key;
    valueT value;
    ChainNode<keyT, valueT>* next;
    
    ChainNode(keyT k, valueT v) : key(k), value(v), next(nullptr) {}
};

inline int djb2Hash(const std::string& str) 
{
    unsigned int hash = 5381;
    for (char c : str) 
    {
        hash = ((hash << 5) + hash) + static_cast<unsigned char>(c);
    }

    return static_cast<int>(hash & 0x7FFFFFFF);
}

inline int djb2Hash(const char* str) 
{
    unsigned int hash = 5381;
    int c;
    while ((c = *str++)) 
    {
        hash = ((hash << 5) + hash) + c;
    }

    return static_cast<int>(hash & 0x7FFFFFFF);
}

template <typename T>
struct KeyHasher 
{
    int operator()(const T& key, int capacity) const 
    {
        return std::hash<T>{}(key) % capacity;
    }
};

template <>
struct KeyHasher<int> 
{
    int operator()(const int& key, int capacity) const 
    {
        return key % capacity;
    }
};

template <>
struct KeyHasher<std::string> {
    int operator()(const std::string& key, int capacity) const 
    {
        return djb2Hash(key) % capacity;
    }
};

template <>
struct KeyHasher<const char*> 
{
    int operator()(const char* key, int capacity) const 
    {
        return djb2Hash(key) % capacity;
    }
};

template <>
struct KeyHasher<char*> 
{
    int operator()(char* key, int capacity) const {
        return djb2Hash(key) % capacity;
    }
};

template <typename keyT, typename valueT>
class ChainHashTable 
{
private:
    ChainNode<keyT, valueT>** table;
    KeyHasher<keyT> hasher;
    int capacity;
    int size;

public:
    ChainHashTable(int tableSize = TABLE_SIZE);
    ChainHashTable(const ChainHashTable& other);
    ChainHashTable& operator=(const ChainHashTable& other);
    ~ChainHashTable();

    bool insert(keyT key, valueT value);
    valueT search(keyT key) const;
    bool remove(keyT key);
    bool contains(keyT key) const;

    bool isEmpty() const { return size == 0; }
    int getSize() const { return size; }
    int getCapacity() const { return capacity; }
    myVector<std::pair<keyT, valueT>> getAll() const;
#if !DISABLE_SERIALIZATION
    bool serializeBinary(const string& filename) const;
    bool deserializeBinary(const string& filename);
    bool serializeText(const string& filename) const;
    bool deserializeText(const string& filename);
#endif
    void print() const;

private:
    int hashFunction(keyT key) const;
    void clear();
    void copyFrom(const ChainHashTable& other);
};

template <typename keyT, typename valueT>
ChainHashTable<keyT, valueT>::ChainHashTable(int tableSize) : capacity(tableSize), size(0) 
{
    table = new ChainNode<keyT, valueT>*[capacity]();
    for (int i = 0; i < capacity; i++) 
    {
        table[i] = nullptr;
    }
}

template <typename keyT, typename valueT>
ChainHashTable<keyT, valueT>::ChainHashTable(const ChainHashTable& other) 
    : capacity(other.capacity), size(0) 
{
    table = new ChainNode<keyT, valueT>*[capacity]();
    for (int i = 0; i < capacity; i++) 
    {
        table[i] = nullptr;
    }

    copyFrom(other);
}

template <typename keyT, typename valueT>
ChainHashTable<keyT, valueT>& ChainHashTable<keyT, valueT>::operator=(const ChainHashTable& other) 
{
    if (this != &other) 
    {
        clear();
        delete[] table;
        
        capacity = other.capacity;
        size = 0;
        table = new ChainNode<keyT, valueT>*[capacity]();
        for (int i = 0; i < capacity; i++) 
        {
            table[i] = nullptr;
        }
        copyFrom(other);
    }
    return *this;
}

template <typename keyT, typename valueT>
ChainHashTable<keyT, valueT>::~ChainHashTable() 
{
    clear();
    delete[] table;
}

template <typename keyT, typename valueT>
void ChainHashTable<keyT, valueT>::clear() 
{
    for (int i = 0; i < capacity; i++) 
    {
        ChainNode<keyT, valueT>* current = table[i];

        while (current != nullptr) 
        {
            ChainNode<keyT, valueT>* temp = current;
            current = current->next;
            delete temp;
        }

        table[i] = nullptr;
    }

    size = 0;
}

template <typename keyT, typename valueT>
void ChainHashTable<keyT, valueT>::copyFrom(const ChainHashTable& other) 
{
    for (int i = 0; i < other.capacity; i++) 
    {
        ChainNode<keyT, valueT>* current = other.table[i];

        while (current != nullptr) 
        {
            insert(current->key, current->value);
            current = current->next;
        }
    }
}

template <typename keyT, typename valueT>
bool ChainHashTable<keyT, valueT>::insert(keyT key, valueT value) 
{   
    int index = hashFunction(key);
    ChainNode<keyT, valueT>* newNode = new ChainNode<keyT, valueT>(key, value);

    newNode->next = table[index];
    table[index] = newNode;
    size++;
    
    return true;
}

template <typename keyT, typename valueT>
valueT ChainHashTable<keyT, valueT>::search(keyT key) const 
{
    int index = hashFunction(key);
    ChainNode<keyT, valueT>* current = table[index];
    
    while (current != nullptr) 
    {
        if (current->key == key) 
        {
            return current->value;
        }

        current = current->next;
    }
    
    return valueT();
}

template <typename keyT, typename valueT>
bool ChainHashTable<keyT, valueT>::remove(keyT key) 
{
    int index = hashFunction(key);
    ChainNode<keyT, valueT>* current = table[index];
    ChainNode<keyT, valueT>* prev = nullptr;
    
    while (current != nullptr) 
    {
        if (current->key == key) 
        {
            if (prev == nullptr) 
            {
                table[index] = current->next;
            } 
            else 
            {
                prev->next = current->next;
            }
            delete current;
            size--;
            return true;
        }

        prev = current;
        current = current->next;
    }
    
    return false;
}

template <typename keyT, typename valueT>
bool ChainHashTable<keyT, valueT>::contains(keyT key) const 
{
    int index = hashFunction(key);
    ChainNode<keyT, valueT>* current = table[index];
    
    while (current != nullptr) 
    {
        if (current->key == key) 
        {
            return true;
        }

        current = current->next;
    }
    
    return false;
}

template <typename keyT, typename valueT>
int ChainHashTable<keyT, valueT>::hashFunction(keyT key) const 
{
    return hasher(key, capacity);
}

template <typename keyT, typename valueT>
void ChainHashTable<keyT, valueT>::print() const 
{
    cout << "Хеш-таблица (метод цепочек, размер: " << size << "):" << endl;
    bool hasElements = false;
    for (int i = 0; i < capacity; i++) 
    {
        if (table[i] != nullptr) 
        {
            cout << "Индекс " << i << ": ";
            ChainNode<keyT, valueT>* current = table[i];

            while (current != nullptr) 
            {
                cout << "(" << current->key << "," << current->value << ")";
                if (current->next != nullptr) 
                {
                    cout << " -> ";
                }
                current = current->next;
            }

            cout << endl;
            hasElements = true;
        }
    }
    if (!hasElements) 
    {
        cout << "Таблица пуста" << endl;
    }
    cout << endl;
}

template <typename keyT, typename valueT>
myVector<std::pair<keyT, valueT>> ChainHashTable<keyT, valueT>::getAll() const 
{
    myVector<pair<keyT, valueT>> result;
    for (int i = 0; i < capacity; i++) 
    {
        ChainNode<keyT, valueT>* current = table[i];

        while (current != nullptr) 
        {
            result.push_back({current->key, current->value});
            current = current->next;
        }
    }
    return result;
}
#if !DISABLE_SERIALIZATION
template <typename keyT, typename valueT>
bool ChainHashTable<keyT, valueT>::serializeBinary(const string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    file.write(reinterpret_cast<const char*>(&capacity), sizeof(capacity));
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    
    for (int i = 0; i < capacity; i++) {
        ChainNode<keyT, valueT>* current = table[i];
        int chainSize = 0;
        ChainNode<keyT, valueT>* temp = current;
        
        while (temp != nullptr) {
            chainSize++;
            temp = temp->next;
        }
        
        file.write(reinterpret_cast<const char*>(&chainSize), sizeof(chainSize));
        
        while (current != nullptr) {
            // Для строковых ключей
            if constexpr (is_same<keyT, string>::value) {
                size_t keyLen = current->key.length();
                file.write(reinterpret_cast<const char*>(&keyLen), sizeof(keyLen));
                file.write(current->key.c_str(), keyLen);
            } else {
                file.write(reinterpret_cast<const char*>(&current->key), sizeof(current->key));
            }
            
            // Для строковых значений
            if constexpr (is_same<valueT, string>::value) {
                size_t valLen = current->value.length();
                file.write(reinterpret_cast<const char*>(&valLen), sizeof(valLen));
                file.write(current->value.c_str(), valLen);
            } else {
                file.write(reinterpret_cast<const char*>(&current->value), sizeof(current->value));
            }
            
            current = current->next;
        }
    }
    
    file.close();
    return true;
}

// Бинарная десериализация
template <typename keyT, typename valueT>
bool ChainHashTable<keyT, valueT>::deserializeBinary(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    clear();
    
    int savedCapacity, savedSize;
    file.read(reinterpret_cast<char*>(&savedCapacity), sizeof(savedCapacity));
    file.read(reinterpret_cast<char*>(&savedSize), sizeof(savedSize));
    
    if (savedCapacity != capacity) {
        delete[] table;
        capacity = savedCapacity;
        table = new ChainNode<keyT, valueT>*[capacity]();
        for (int i = 0; i < capacity; i++) {
            table[i] = nullptr;
        }
    }
    
    for (int i = 0; i < savedCapacity; i++) {
        int chainSize;
        file.read(reinterpret_cast<char*>(&chainSize), sizeof(chainSize));
        
        for (int j = 0; j < chainSize; j++) {
            keyT key;
            valueT value;
            
            // Для строковых ключей
            if constexpr (is_same<keyT, string>::value) {
                size_t keyLen;
                file.read(reinterpret_cast<char*>(&keyLen), sizeof(keyLen));
                char* keyBuffer = new char[keyLen + 1];
                file.read(keyBuffer, keyLen);
                keyBuffer[keyLen] = '\0';
                key = string(keyBuffer);
                delete[] keyBuffer;
            } else {
                file.read(reinterpret_cast<char*>(&key), sizeof(key));
            }
            
            // Для строковых значений
            if constexpr (is_same<valueT, string>::value) {
                size_t valLen;
                file.read(reinterpret_cast<char*>(&valLen), sizeof(valLen));
                char* valBuffer = new char[valLen + 1];
                file.read(valBuffer, valLen);
                valBuffer[valLen] = '\0';
                value = string(valBuffer);
                delete[] valBuffer;
            } else {
                file.read(reinterpret_cast<char*>(&value), sizeof(value));
            }
            
            insert(key, value);
        }
    }
    
    file.close();
    return true;
}

// Текстовая сериализация
template <typename keyT, typename valueT>
bool ChainHashTable<keyT, valueT>::serializeText(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    file << capacity << endl;
    file << size << endl;
    
    for (int i = 0; i < capacity; i++) {
        ChainNode<keyT, valueT>* current = table[i];
        int chainSize = 0;
        
        while (current != nullptr) {
            chainSize++;
            current = current->next;
        }
        
        file << chainSize << endl;
        
        current = table[i];
        while (current != nullptr) {
            file << current->key << " " << current->value << endl;
            current = current->next;
        }
    }
    
    file.close();
    return true;
}

// Текстовая десериализация
template <typename keyT, typename valueT>
bool ChainHashTable<keyT, valueT>::deserializeText(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    clear();
    
    int savedCapacity, savedSize;
    file >> savedCapacity >> savedSize;
    
    if (savedCapacity != capacity) {
        delete[] table;
        capacity = savedCapacity;
        table = new ChainNode<keyT, valueT>*[capacity]();
        for (int i = 0; i < capacity; i++) {
            table[i] = nullptr;
        }
    }
    
    for (int i = 0; i < savedCapacity; i++) {
        int chainSize;
        file >> chainSize;
        
        for (int j = 0; j < chainSize; j++) {
            keyT key;
            valueT value;
            file >> key >> value;
            insert(key, value);
        }
    }
    
    file.close();
    return true;
}
#endif
#endif