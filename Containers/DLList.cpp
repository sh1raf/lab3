#include <iostream>
#include <stdexcept>
#include <fstream>
#include "DLList.h"
#define DISABLE_SERIALIZATION 1
using namespace std;

// Конструктор
DLList::DLList() : head(nullptr), tail(nullptr), size(0) {}

// Деструктор
DLList::~DLList() {
    Destroy();
}

// Создание узла
DLNode* CreateDLNode(string value) {
    return new DLNode(value);
}

void DLList::AddToHead(string value) {
    DLNode* new_node = new DLNode(value);
    
    if (head == nullptr) {
        head = new_node;
        tail = new_node;
    } else {
        new_node->next = head;
        head->prev = new_node;
        head = new_node;
    }
    size++;
}

void DLList::AddToTail(string value) {
    DLNode* new_node = new DLNode(value);
    
    if (tail == nullptr) {
        head = new_node;
        tail = new_node;
    } else {
        new_node->prev = tail;
        tail->next = new_node;
        tail = new_node;
    }
    size++;
}

void DLList::AddBefore(string target_value, string new_value) {
    DLNode* current = head;
    while (current != nullptr && current->value != target_value) {
        current = current->next;
    }
    
    if (current == nullptr) {
        throw runtime_error("Target value not found");
    }
    
    if (current == head) {
        AddToHead(new_value);
        return;
    }
    
    DLNode* new_node = new DLNode(new_value);
    new_node->prev = current->prev;
    new_node->next = current;
    current->prev->next = new_node;
    current->prev = new_node;
    size++;
}

void DLList::AddAfter(string target_value, string new_value) {
    DLNode* current = head;
    while (current != nullptr && current->value != target_value) {
        current = current->next;
    }
    
    if (current == nullptr) {
        throw runtime_error("Target value not found");
    }
    
    if (current == tail) {
        AddToTail(new_value);
        return;
    }
    
    DLNode* new_node = new DLNode(new_value);
    new_node->prev = current;
    new_node->next = current->next;
    current->next->prev = new_node;
    current->next = new_node;
    size++;
}

void DLList::RemoveHead() {
    if (head == nullptr) {
        throw runtime_error("List is empty");
    }
    
    DLNode* temp = head;
    head = head->next;
    
    if (head != nullptr) {
        head->prev = nullptr;
    } else {
        tail = nullptr;
    }
    
    delete temp;
    size--;
}

void DLList::RemoveTail() {
    if (tail == nullptr) {
        throw runtime_error("List is empty");
    }
    
    DLNode* temp = tail;
    tail = tail->prev;
    
    if (tail != nullptr) {
        tail->next = nullptr;
    } else {
        head = nullptr;
    }
    
    delete temp;
    size--;
}

void DLList::RemoveBefore(string target_value) {
    DLNode* current = head;
    while (current != nullptr && current->value != target_value) {
        current = current->next;
    }
    
    if (current == nullptr || current->prev == nullptr) {
        throw runtime_error("Target value not found or no element before");
    }
    
    DLNode* to_remove = current->prev;
    
    if (to_remove == head) {
        RemoveHead();
        return;
    }
    
    to_remove->prev->next = current;
    current->prev = to_remove->prev;
    
    delete to_remove;
    size--;
}

void DLList::RemoveAfter(string target_value) {
    DLNode* current = head;
    while (current != nullptr && current->value != target_value) {
        current = current->next;
    }
    
    if (current == nullptr || current->next == nullptr) {
        throw runtime_error("Target value not found or no element after");
    }
    
    DLNode* to_remove = current->next;
    
    if (to_remove == tail) {
        RemoveTail();
        return;
    }
    
    current->next = to_remove->next;
    to_remove->next->prev = current;
    
    delete to_remove;
    size--;
}

void DLList::RemoveByValue(string value) {
    DLNode* current = head;
    while (current != nullptr && current->value != value) {
        current = current->next;
    }
    
    if (current == nullptr) {
        throw runtime_error("Value not found");
    }
    
    if (current == head) {
        RemoveHead();
        return;
    }
    
    if (current == tail) {
        RemoveTail();
        return;
    }
    
    current->prev->next = current->next;
    current->next->prev = current->prev;
    
    delete current;
    size--;
}

DLNode* DLList::FindByValue(string value) {
    DLNode* current = head;
    while (current != nullptr) {
        if (current->value == value) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

DLNode* DLList::GetHead() {
    return head;
}

DLNode* DLList::GetTail() {
    return tail;
}

bool DLList::IsEmpty() const {
    return head == nullptr;
}

int DLList::GetSize() const {
    return size;
}

void DLList::PrintForward() {
    DLNode* current = head;
    cout << "[";

    while (current != nullptr) {
        cout << current->value;
        
        if (current->next != nullptr) {
            cout << " <-> ";
        }
        current = current->next;
    }
    cout << "]" << endl;
}

void DLList::PrintBackward() {
    DLNode* current = tail;
    cout << "[";

    while (current != nullptr) {
        cout << current->value;

        if (current->prev != nullptr) {
            cout << " <-> ";
        }
        current = current->prev;
    }
    cout << "]" << endl;
}

void DLList::PrintDetailed() {
    DLNode* current = head;
    int index = 0;
    while (current != nullptr) {
        cout << "Index " << index << ": " << current->value;
        if (current == head) 
            cout << " (HEAD)";
        if (current == tail) 
            cout << " (TAIL)";
        cout << " [prev: " << (current->prev ? current->prev->value : "NULL");
        cout << ", next: " << (current->next ? current->next->value : "NULL") << "]";
        cout << endl;

        current = current->next;
        index++;
    }
}

void DLList::Clear() {
    Destroy();
}

void DLList::Destroy() {
    DLNode* current = head;
    while (current != nullptr) {
        DLNode* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
}
#if !DISABLE_SERIALIZATION
bool DLList::SerializeBinary(const string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    
    DLNode* current = head;
    while (current != nullptr) {
        size_t len = current->value.length();
        file.write(reinterpret_cast<const char*>(&len), sizeof(len));
        file.write(current->value.c_str(), len);
        current = current->next;
    }
    
    file.close();
    return true;
}

// Бинарная десериализация
bool DLList::DeserializeBinary(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    Destroy();
    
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
        
        AddToTail(value);
    }
    
    file.close();
    return true;
}

// Текстовая сериализация
bool DLList::SerializeText(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    file << size << endl;
    
    DLNode* current = head;
    while (current != nullptr) {
        file << current->value << endl;
        current = current->next;
    }
    
    file.close();
    return true;
}

// Текстовая десериализация
bool DLList::DeserializeText(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    Destroy();
    
    int savedSize;
    file >> savedSize;
    file.ignore();
    
    for (int i = 0; i < savedSize; i++) {
        string value;
        getline(file, value);
        AddToTail(value);
    }
    
    file.close();
    return true;
}
#endif