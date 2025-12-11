#include <iostream>
#include <string>
#include <vector>
#include <fstream>
// #include "Stack.h"
// #include "Queue.h"
// #include "SLList.h"
// #include "DLList.h"
// #include "DynamicArrays.h"
#include "rbtree.h"
// #include "hashtable.hpp"
#include <iomanip>
#include <algorithm>

using namespace std;


// void demoStackSerialization() {
//     cout << "=== Демонстрация сериализации Stack ===" << endl;
    
//     Stack stack;
//     stack.Push("Third");
//     stack.Push("Second");
//     stack.Push("First");
    
//     cout << "Исходный стек:" << endl;
//     stack.Print();
    
//     // Текстовая сериализация
//     stack.SerializeText("stack_text.txt");
//     cout << "Текстовая сериализация выполнена" << endl;
    
//     // Бинарная сериализация
//     stack.SerializeBinary("stack_binary.bin");
//     cout << "Бинарная сериализация выполнена" << endl;

//     // Десериализация
//     Stack stack2;
//     stack2.DeserializeText("stack_text.txt");
//     cout << "Стек после десериализации из текстового файла:" << endl;
//     stack2.Print();
    
//     Stack stack3;
//     stack3.DeserializeBinary("stack_binary.bin");
//     cout << "Стек после десериализации из бинарного файла:" << endl;
//     stack3.Print();
    
//     cout << endl;
// }

// void demoQueueSerialization() {
//     cout << "=== Демонстрация сериализации Queue ===" << endl;
    
//     Queue queue;
//     queue.Enqueue("First");
//     queue.Enqueue("Second");
//     queue.Enqueue("Third");
    
//     cout << "Исходная очередь:" << endl;
//     queue.Print();
    
//     // Текстовая сериализация
//     queue.SerializeText("queue_text.txt");
//     cout << "Текстовая сериализация выполнена" << endl;

//     // Бинарная сериализация
//     queue.SerializeBinary("queue_binary.bin");
//     cout << "Бинарная сериализация выполнена" << endl;

//     // Десериализация
//     Queue queue2;
//     queue2.DeserializeText("queue_text.txt");
//     cout << "Очередь после десериализации из текстового файла:" << endl;
//     queue2.Print();
    
//     Queue queue3;
//     queue3.DeserializeBinary("queue_binary.bin");
//     cout << "Очередь после десериализации из бинарного файла:" << endl;
//     queue3.Print();
    
//     cout << endl;
// }

// void demoSLListSerialization() {
//     cout << "=== Демонстрация сериализации SLList ===" << endl;
    
//     SLList list;
//     list.AddToHead("Node3");
//     list.AddToHead("Node2");
//     list.AddToHead("Node1");
//     list.AddToTail("Node4");
    
//     cout << "Исходный односвязный список:" << endl;
//     list.PrintForward();
    
//     // Текстовая сериализация
//     list.SerializeText("sllist_text.txt");
//     cout << "Текстовая сериализация выполнена" << endl;

//     // Бинарная сериализация
//     list.SerializeBinary("sllist_binary.bin");
//     cout << "Бинарная сериализация выполнена" << endl;

//     // Десериализация
//     SLList list2;
//     list2.DeserializeText("sllist_text.txt");
//     cout << "Список после десериализации из текстового файла:" << endl;
//     list2.PrintForward();
    
//     SLList list3;
//     list3.DeserializeBinary("sllist_binary.bin");
//     cout << "Список после десериализации из бинарного файла:" << endl;
//     list3.PrintForward();
    
//     cout << endl;
// }

// void demoDLListSerialization() {
//     cout << "=== Демонстрация сериализации DLList ===" << endl;
    
//     DLList list;
//     list.AddToHead("Node3");
//     list.AddToHead("Node2");
//     list.AddToHead("Node1");
//     list.AddToTail("Node4");
    
//     cout << "Исходный двусвязный список:" << endl;
//     list.PrintForward();
    
//     // Текстовая сериализация
//     list.SerializeText("dllist_text.txt");
//     cout << "Текстовая сериализация выполнена" << endl;

//     // Бинарная сериализация
//     list.SerializeBinary("dllist_binary.bin");
//     cout << "Бинарная сериализация выполнена" << endl;

//     // Десериализация
//     DLList list2;
//     list2.DeserializeText("dllist_text.txt");
//     cout << "Список после десериализации из текстового файла:" << endl;
//     list2.PrintForward();
    
//     DLList list3;
//     list3.DeserializeBinary("dllist_binary.bin");
//     cout << "Список после десериализации из бинарного файла:" << endl;
//     list3.PrintForward();
    
//     cout << endl;
// }

// void demoDynamicArraySerialization() {
//     cout << "=== Демонстрация сериализации DynamicArray ===" << endl;
    
//     DynamicArray array(5);
//     array.Append("Element1");
//     array.Append("Element2");
//     array.Append("Element3");
//     array.Append("Element4");
    
//     cout << "Исходный динамический массив:" << endl;
//     array.Print();
//     cout << "Размер: " << array.GetSize() 
//          << ", Емкость: " << array.GetCapacity() << endl;
    
//     // Текстовая сериализация
//     array.SerializeText("array_text.txt");
//     cout << "Текстовая сериализация выполнена" << endl;

//     // Бинарная сериализация
//     array.SerializeBinary("array_binary.bin");
//     cout << "Бинарная сериализация выполнена" << endl;

//     // Десериализация
//     DynamicArray array2(1);
//     array2.DeserializeText("array_text.txt");
//     cout << "Массив после десериализации из текстового файла:" << endl;
//     array2.Print();
//     cout << "Размер: " << array2.GetSize() 
//          << ", Емкость: " << array2.GetCapacity() << endl;
    
//     DynamicArray array3(1);
//     array3.DeserializeBinary("array_binary.bin");
//     cout << "Массив после десериализации из бинарного файла:" << endl;
//     array3.Print();
//     cout << "Размер: " << array3.GetSize() 
//          << ", Емкость: " << array3.GetCapacity() << endl;
    
//     cout << endl;
// }

// void demoRBTreeSerialization() {
//     cout << "=== Демонстрация сериализации RBTree ===" << endl;
    
//     RBTree tree;
//     tree.Insert(50);
//     tree.Insert(30);
//     tree.Insert(70);
//     tree.Insert(20);
//     tree.Insert(40);
//     tree.Insert(60);
//     tree.Insert(80);
    
//     cout << "Исходное красно-черное дерево:" << endl;
//     tree.Print();
    
//     // Текстовая сериализация
//     tree.SerializeText("tree_text.txt");
//     cout << "Текстовая сериализация выполнена" << endl;

//     // Бинарная сериализация
//     tree.SerializeBinary("tree_binary.bin");
//     cout << "Бинарная сериализация выполнена" << endl;

//     // Десериализация
//     RBTree tree2;
//     tree2.DeserializeText("tree_text.txt");
//     cout << "Дерево после десериализации из текстового файла:" << endl;
//     tree2.Print();
    
//     RBTree tree3;
//     tree3.DeserializeBinary("tree_binary.bin");
//     cout << "Дерево после десериализации из бинарного файла:" << endl;
//     tree3.Print();
    
//     cout << endl;
// }

// void compareFileSizes() {
//     cout << "=== Сравнение размеров файлов ===" << endl;
    
//     struct FileInfo {
//         string name;
//         size_t size;
//     };
    
//     vector<string> files = {
//         "stack_text.txt", "stack_binary.bin",
//         "queue_text.txt", "queue_binary.bin",
//         "sllist_text.txt", "sllist_binary.bin",
//         "dllist_text.txt", "dllist_binary.bin",
//         "array_text.txt", "array_binary.bin",
//         "tree_text.txt", "tree_binary.bin"
//     };
    
//     vector<FileInfo> fileInfos;
    
//     for (const auto& filename : files) {
//         ifstream file(filename, ios::binary | ios::ate);
//         if (file.is_open()) {
//             size_t size = file.tellg();
//             fileInfos.push_back({filename, size});
//             file.close();
//         }
//     }
    
//     // Сортировка по размеру
//     sort(fileInfos.begin(), fileInfos.end(), 
//          [](const FileInfo& a, const FileInfo& b) {
//              return a.size < b.size;
//          });
    
//     cout << setw(25) << left << "Имя файла" << "Размер (байт)" << endl;
//     cout << string(40, '-') << endl;
    
//     for (const auto& info : fileInfos) {
//         cout << setw(25) << left << info.name << info.size << endl;
//     }
    
//     cout << endl;
// }

int main() {

    RBTree tree;

    tree.Insert(50);
    tree.Insert(30);
    tree.Insert(70);
    tree.Insert(20);
    tree.Insert(40);
    tree.Insert(60);
    tree.Insert(80);
    
    cout << "Исходное красно-черное дерево:" << endl;
    tree.Print();
    
    tree.SerializeText("tree_text.txt");

    tree.SerializeBinary("tree_binary.bin");

    RBTree tree2;
    tree2.DeserializeText("tree_text.txt");
    cout << "Дерево после десериализации из текстового файла:" << endl;
    tree2.Print();
    
    RBTree tree3;
    tree3.DeserializeBinary("tree_binary.bin");
    cout << "Дерево после десериализации из бинарного файла:" << endl;
    tree3.Print();
    
    
    return 0;
}