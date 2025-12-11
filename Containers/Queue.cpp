#include <iostream>
#include <stdexcept>
#include <fstream>
#include "Queue.h"
#define DISABLE_SERIALIZATION 1
using namespace std;

Queue::Queue() : front(nullptr), rear(nullptr), size(0) {}

Queue::~Queue() {
    Clear();
}

void Queue::Enqueue(string value) {
    QueueNode* new_node = new QueueNode(value);
    
    if (IsEmpty()) {
        front = new_node;
        rear = new_node;
    } else {
        rear->next = new_node;
        rear = new_node;
    }
    size++;
}

string Queue::Dequeue() {
    if (IsEmpty()) {
        throw runtime_error("Queue is empty");
    }
    
    QueueNode* temp = front;
    string value = temp->data;
    front = front->next;
    
    if (front == nullptr) {
        rear = nullptr;
    }
    
    delete temp;
    size--;
    return value;
}

string Queue::Peek() const {
    if (IsEmpty()) {
        throw runtime_error("Queue is empty");
    }
    return front->data;
}

bool Queue::IsEmpty() const {
    return front == nullptr;
}

int Queue::GetSize() const {
    return size;
}

void Queue::Print() const {
    if (IsEmpty()) {
        cout << "Queue is empty" << endl;
        return;
    }
    
    cout << "Queue (front to rear): ";
    QueueNode* current = front;
    while (current != nullptr) {
        cout << current->data;
        if (current->next != nullptr) {
            cout << " -> ";
        }
        current = current->next;
    }
    cout << endl;
}

void Queue::Clear() {
    while (!IsEmpty()) {
        Dequeue();
    }
}
#if !DISABLE_SERIALIZATION
bool Queue::SerializeBinary(const string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));
    
    QueueNode* current = front;
    while (current != nullptr) {
        size_t len = current->data.length();
        file.write(reinterpret_cast<const char*>(&len), sizeof(len));
        file.write(current->data.c_str(), len);
        current = current->next;
    }
    
    file.close();
    return true;
}

// Бинарная десериализация
bool Queue::DeserializeBinary(const string& filename) {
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
        
        Enqueue(value);
    }
    
    file.close();
    return true;
}

// Текстовая сериализация
bool Queue::SerializeText(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    
    file << size << endl;
    
    QueueNode* current = front;
    while (current != nullptr) {
        file << current->data << endl;
        current = current->next;
    }
    
    file.close();
    return true;
}

// Текстовая десериализация
bool Queue::DeserializeText(const string& filename) {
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
        Enqueue(value);
    }
    
    file.close();
    return true;
}
#endif