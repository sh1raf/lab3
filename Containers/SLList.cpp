#include <iostream>
#include <stdexcept>
#include <fstream>
#include "SLList.h"
#define DISABLE_SERIALIZATION 1
using namespace std;

SLList::SLList() : head(nullptr), tail(nullptr), size(0) {}

SLList::~SLList() {
    SLNode* current = head;
    while (current != nullptr) {
        SLNode* temp = current;
        current = current->next;
        delete temp;
    }
}

void SLList::AddToHead(string value) {
    SLNode* new_node = new SLNode(value);
    
    if (tail == nullptr) {
        head = new_node;
        tail = new_node;
    } else {
        new_node->next = head;
        head = new_node;
    }
    size++;
}

void SLList::AddToTail(string value) {
    SLNode* new_node = new SLNode(value);
    
    if (tail == nullptr) {
        head = new_node;
        tail = new_node;
    } else {
        tail->next = new_node;
        tail = new_node;
    }
    size++;
}

void SLList::AddBefore(string target_value, string new_value) {
    if (head == nullptr) {
        throw runtime_error("List is empty");
    }
    
    if (head->value == target_value) {
        AddToHead(new_value);
        return;
    }
    
    SLNode* current = head;
    while (current->next != nullptr && current->next->value != target_value) {
        current = current->next;
    }
    
    if (current->next == nullptr) {
        throw runtime_error("Target value not found");
    }
    
    SLNode* new_node = new SLNode(new_value);
    new_node->next = current->next;
    current->next = new_node;
    size++;
}

void SLList::AddAfter(string target_value, string new_value) {
    SLNode* current = head;

    if (head == nullptr) {
        throw runtime_error("List is empty");
    }

    while (current != nullptr && current->value != target_value) {
        current = current->next;
    }
    
    if (current == nullptr) {
        throw runtime_error("Target value not found");
    }
    
    SLNode* new_node = new SLNode(new_value);
    new_node->next = current->next;
    current->next = new_node;
    
    if (current == tail) {
        tail = new_node;
    }
    size++;
}

void SLList::RemoveHead() {
    if (head == nullptr) {
        throw runtime_error("List is empty");
    }
    
    SLNode* temp = head;
    head = head->next;
    
    if (head == nullptr) {
        tail = nullptr;
    }
    
    delete temp;
    size--;
}

void SLList::RemoveTail() {
    if (head == nullptr) {
        throw runtime_error("List is empty");
    }
    
    if (head == tail) {
        delete head;
        head = nullptr;
        tail = nullptr;
    } else {
        SLNode* current = head;
        while (current->next != tail) {
            current = current->next;
        }
        
        delete tail;
        current->next = nullptr;
        tail = current;
    }
    size--;
}

void SLList::RemoveBefore(string target_value) {
    if (head == nullptr || head->next == nullptr) {
        throw runtime_error("Not enough elements");
    }
    
    if (head->next->value == target_value) {
        RemoveHead();
        return;
    }
    
    SLNode* current = head;
    while (current->next->next != nullptr && current->next->next->value != target_value) {
        current = current->next;
    }
    
    if (current->next->next == nullptr) {
        throw runtime_error("Target value not found");
    }
    
    SLNode* temp = current->next;
    current->next = current->next->next;
    delete temp;
    size--;
}

void SLList::RemoveAfter(string target_value) {
    SLNode* current = head;
    while (current != nullptr && current->value != target_value) {
        current = current->next;
    }
    
    if (current == nullptr || current->next == nullptr) {
        throw runtime_error("Target value not found or no element after");
    }
    
    SLNode* temp = current->next;
    current->next = current->next->next;
    
    if (temp == tail) {
        tail = current;
    }
    
    delete temp;
    size--;
}

void SLList::RemoveByValue(string value) {
    if (head == nullptr) {
        throw runtime_error("List is empty");
    }
    
    if (head->value == value) {
        RemoveHead();
        return;
    }
    
    SLNode* current = head;
    while (current->next != nullptr && current->next->value != value) {
        current = current->next;
    }
    
    if (current->next == nullptr) {
        throw runtime_error("Value not found");
    }
    
    SLNode* temp = current->next;
    current->next = current->next->next;
    
    if (temp == tail) {
        tail = current;
    }
    
    delete temp;
    size--;
}

SLNode* SLList::FindByValue(string value) {
    SLNode* current = head;
    while (current != nullptr) {
        if (current->value == value) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

SLNode* SLList::GetHead() {
    return head;
}

SLNode* SLList::GetTail() {
    return tail;
}

bool SLList::IsEmpty() const {
    return head == nullptr;
}

int SLList::GetSize() const {
    return size;
}

void SLList::PrintForward() {
    SLNode* current = head;
    cout << "[";

    while (current != nullptr) {
        cout << current->value;
        if (current->next != nullptr) {
            cout << " -> ";
        }
        current = current->next;
    }
    cout << "]" << endl;
}
#if !DISABLE_SERIALIZATION
bool SLList::SerializeBinary(const string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    
    SLNode* current = head;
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
bool SLList::DeserializeBinary(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    SLNode* current = head;
    while (current != nullptr) {
        SLNode* temp = current;
        current = current->next;
        delete temp;
    }
    head = tail = nullptr;
    size = 0;
    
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
bool SLList::SerializeText(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    file << size << endl;
    
    SLNode* current = head;
    while (current != nullptr) {
        file << current->value << endl;
        current = current->next;
    }
    
    file.close();
    return true;
}

// Текстовая десериализация
bool SLList::DeserializeText(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    SLNode* current = head;
    while (current != nullptr) {
        SLNode* temp = current;
        current = current->next;
        delete temp;
    }
    head = tail = nullptr;
    size = 0;
    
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