#include <iostream>
#include <stdexcept>
#include <fstream>
#include "DynamicArrays.h"
#define DISABLE_SERIALIZATION 1

using namespace std;

DynamicArray::DynamicArray(int initial_capacity) 
    : capacity(initial_capacity > 0 ? initial_capacity : 10), size(0) {
    data = new string[capacity];
}

DynamicArray::DynamicArray(const DynamicArray& other) 
    : capacity(other.capacity), size(other.size) {
    data = new string[capacity];
    for (int i = 0; i < size; i++) {
        data[i] = other.data[i];
    }
}

DynamicArray::~DynamicArray() {
    delete[] data;
}

DynamicArray& DynamicArray::operator=(const DynamicArray& other) {
    if (this != &other) {
        delete[] data;
        capacity = other.capacity;
        size = other.size;
        data = new string[capacity];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }
    return *this;
}

void DynamicArray::Resize() {
    int new_capacity = capacity * 2;
    string* new_data = new string[new_capacity];
    
    for (int i = 0; i < size; i++) {
        new_data[i] = data[i];
    }
    
    delete[] data;
    data = new_data;
    capacity = new_capacity;
}

void DynamicArray::CheckIndex(int index) const {
    if (index < 0 || index >= size) {
        throw out_of_range("Index out of range");
    }
}

void DynamicArray::Append(string value) {
    if (size == capacity) {
        Resize();
    }
    data[size] = value;
    size++;
}

void DynamicArray::Insert(int index, string value) {
    if (index < 0 || index > size) {
        throw out_of_range("Index out of range");
    }
    
    if (size == capacity) {
        Resize();
    }
    
    for (int i = size; i > index; i--) {
        data[i] = data[i - 1];
    }
    
    data[index] = value;
    size++;
}

void DynamicArray::RemoveAt(int index) {
    CheckIndex(index);
    
    for (int i = index; i < size - 1; i++) {
        data[i] = data[i + 1];
    }
    size--;
}

string DynamicArray::GetAt(int index) const {
    CheckIndex(index);
    return data[index];
}

void DynamicArray::SetAt(int index, string value) {
    CheckIndex(index);
    data[index] = value;
}

int DynamicArray::Find(string value) const {
    for (int i = 0; i < size; i++) {
        if (data[i] == value) {
            return i;
        }
    }
    return -1;
}

bool DynamicArray::Contains(string value) const {
    return Find(value) != -1;
}

bool DynamicArray::IsEmpty() const {
    return size == 0;
}

int DynamicArray::GetSize() const {
    return size;
}

int DynamicArray::GetCapacity() const {
    return capacity;
}

void DynamicArray::Print() const {
    cout << "[";
    for (int i = 0; i < size; i++) {
        cout << data[i];
        if (i < size - 1) {
            cout << ", ";
        }
    }
    cout << "]" << endl;
}

string& DynamicArray::operator[](int index) {
    CheckIndex(index);
    return data[index];
}

const string& DynamicArray::operator[](int index) const {
    CheckIndex(index);
    return data[index];
}
#if !DISABLE_SERIALIZATION
bool DynamicArray::SerializeBinary(const string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    file.write(reinterpret_cast<const char*>(&capacity), sizeof(capacity));
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    
    for (int i = 0; i < size; i++) {
        size_t len = data[i].length();
        file.write(reinterpret_cast<const char*>(&len), sizeof(len));
        file.write(data[i].c_str(), len);
    }
    
    file.close();
    return true;
}

// Бинарная десериализация
bool DynamicArray::DeserializeBinary(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    int savedCapacity, savedSize;
    file.read(reinterpret_cast<char*>(&savedCapacity), sizeof(savedCapacity));
    file.read(reinterpret_cast<char*>(&savedSize), sizeof(savedSize));
    
    if (savedCapacity != capacity) {
        delete[] data;
        capacity = savedCapacity;
        data = new string[capacity];
    }
    
    size = 0;
    for (int i = 0; i < savedSize; i++) {
        size_t len;
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        
        char* buffer = new char[len + 1];
        file.read(buffer, len);
        buffer[len] = '\0';
        
        data[size] = string(buffer);
        size++;
        
        delete[] buffer;
    }
    
    file.close();
    return true;
}

// Текстовая сериализация
bool DynamicArray::SerializeText(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    file << capacity << endl;
    file << size << endl;
    
    for (int i = 0; i < size; i++) {
        file << data[i] << endl;
    }
    
    file.close();
    return true;
}

// Текстовая десериализация
bool DynamicArray::DeserializeText(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    int savedCapacity, savedSize;
    file >> savedCapacity >> savedSize;
    
    if (savedCapacity != capacity) {
        delete[] data;
        capacity = savedCapacity;
        data = new string[capacity];
    }
    
    size = 0;
    file.ignore(); // Пропускаем символ новой строки
    
    for (int i = 0; i < savedSize; i++) {
        string value;
        getline(file, value);
        data[size] = value;
        size++;
    }
    
    file.close();
    return true;
}
#endif