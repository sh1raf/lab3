#include <iostream>
#include <stdexcept>
#include <fstream>
#include <vector>
#include "Stack.h"
#define DISABLE_SERIALIZATION 1
using namespace std;

Stack::Stack() : top(nullptr), size(0) {}

Stack::~Stack() {
    Clear();
}

void Stack::Push(string value) {
    StackNode* new_node = new StackNode(value);
    new_node->next = top;
    top = new_node;
    size++;
}

string Stack::Pop() {
    if (IsEmpty()) {
        throw runtime_error("Stack is empty");
    }
    
    StackNode* temp = top;
    string value = temp->data;
    top = top->next;
    delete temp;
    size--;
    return value;
}

string Stack::Peek() const {
    if (IsEmpty()) {
        throw runtime_error("Stack is empty");
    }
    return top->data;
}

bool Stack::IsEmpty() const {
    return top == nullptr;
}

int Stack::GetSize() const {
    return size;
}

void Stack::Print() const {
    if (IsEmpty()) {
        cout << "Stack is empty" << endl;
        return;
    }
    
    cout << "Stack (top to bottom): ";
    StackNode* current = top;
    while (current != nullptr) {
        cout << current->data;
        if (current->next != nullptr) {
            cout << " -> ";
        }
        current = current->next;
    }
    cout << endl;
}

void Stack::Clear() {
    while (!IsEmpty()) {
        Pop();
    }
}
#if !DISABLE_SERIALIZATION
bool Stack::SerializeBinary(const string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    
    vector<string> temp;
    StackNode* current = top;
    while (current != nullptr) {
        temp.push_back(current->data);
        current = current->next;
    }
    
    for (auto it = temp.rbegin(); it != temp.rend(); ++it) {
        size_t len = it->length();
        file.write(reinterpret_cast<const char*>(&len), sizeof(len));
        file.write(it->c_str(), len);
    }
    
    file.close();
    return true;
}

// Бинарная десериализация
bool Stack::DeserializeBinary(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    Clear();
    
    int savedSize;
    file.read(reinterpret_cast<char*>(&savedSize), sizeof(savedSize));
    
    for (int i = 0; i < savedSize; i++) {
        size_t len;
        file.read(reinterpret_cast<char*>(&len), sizeof(len));
        
        char* buffer = new char[len + 1];
        file.read(buffer, len);
        buffer[len] = '\0';
        
        string value(buffer);
        delete[] buffer;
        
        Push(value);
    }
    
    file.close();
    return true;
}

// Текстовая сериализация
bool Stack::SerializeText(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    file << size << endl;
    
    vector<string> temp;
    StackNode* current = top;
    while (current != nullptr) {
        temp.push_back(current->data);
        current = current->next;
    }
    
    for (auto it = temp.rbegin(); it != temp.rend(); ++it) {
        file << *it << endl;
    }
    
    file.close();
    return true;
}

// Текстовая десериализация
bool Stack::DeserializeText(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    Clear();
    
    int savedSize;
    file >> savedSize;
    file.ignore();
    
    for (int i = 0; i < savedSize; i++) {
        string value;
        getline(file, value);
        Push(value);
    }
    
    file.close();
    return true;
}
#endif