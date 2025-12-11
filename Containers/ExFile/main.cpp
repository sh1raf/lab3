#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "../DynamicArrays.h"
#include "../SLList.h"
#include "../DLList.h"
#include "../Stack.h"
#include "../Queue.h"
#include "../rbtree.h"
#include "../set.h"
#include <functional>

using namespace std;

// Глобальная база данных
map<string, Array*> arrays;           // M - массивы
map<string, SLList*> slists;          // F - односвязные списки  
map<string, DLList*> dlists;          // L - двусвязные списки
map<string, Stack*> stacks;           // S - стеки
map<string, Queue*> queues;           // Q - очереди
map<string, RBTree*> trees;
map<string, Set*> sets;

// Функции для работы с файлом
void SaveToFile(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << " for writing" << endl;
        return;
    }

    // Сохранение массивов
    for (const auto& pair : arrays) {
        file << "[ARRAY." << pair.first << "]" << endl;
        Array* arr = pair.second;
        for (int i = 0; i < arr->size; i++) {
            file << arr->data[i] << endl;
        }
        file << "[END]" << endl;
    }

    // Сохранение односвязных списков
    for (const auto& pair : slists) {
        file << "[SLIST." << pair.first << "]" << endl;
        SLList* list = pair.second;
        SLNode* current = list->head;
        while (current != nullptr) {
            file << current->value << endl;
            current = current->next;
        }
        file << "[END]" << endl;
    }

    // Сохранение стеков
    for (const auto& pair : stacks) {
        file << "[STACK." << pair.first << "]" << endl;
        Stack* stack = pair.second;
        // Для сохранения в правильном порядке используем временный стек
        Stack* temp = CreateStack();
        StackNode* current = stack->top;
        while (current != nullptr) {
            PushStack(temp, current->data);
            current = current->next;
        }
        current = temp->top;
        while (current != nullptr) {
            file << current->data << endl;
            current = current->next;
        }
        DestroyStack(temp);
        file << "[END]" << endl;
    }

    // Сохранение очередей
    for (const auto& pair : queues) {
        file << "[QUEUE." << pair.first << "]" << endl;
        Queue* queue = pair.second;
        QueueNode* current = queue->front;
        while (current != nullptr) {
            file << current->data << endl;
            current = current->next;
        }
        file << "[END]" << endl;
    }

        // Сохранение двусвязных списков
    for (const auto& pair : dlists) {
        file << "[DLIST." << pair.first << "]" << endl;
        DLList* list = pair.second;
        DLNode* current = list->head;
        while (current != nullptr) {
            file << current->value << endl;
            current = current->next;
        }
        file << "[END]" << endl;
    }

    for (const auto& pair : trees) {
        file << "[TREE." << pair.first << "]" << endl;
        RBTree* tree = pair.second;
        
        // Функция для in-order обхода и сохранения значений
        vector<int> values;
        function<void(RBTreeNode*)> inOrder = [&](RBTreeNode* node) {
            if (node != tree->nil) {
                inOrder(node->left);
                values.push_back(node->data);
                inOrder(node->right);
            }
        };
        
        inOrder(tree->root);
        for (int val : values) {
            file << val << endl;
        }
        file << "[END]" << endl;
    }

    for (const auto& pair : sets) {
        file << "[SET." << pair.first << "]" << endl;
        Set* set = pair.second;
        
        // Контекст для сохранения значений
        struct SaveContext {
            std::ofstream* file;
        } saveCtx = {&file};
        
        // Callback для сохранения каждого значения
        auto saveCallback = [](int value, void* context) {
            SaveContext* ctx = (SaveContext*)context;
            *(ctx->file) << value << endl;
        };
        
        setForEach(set, saveCallback, &saveCtx);
        file << "[END]" << endl;
    }

    file.close();
}

// Вспомогательная функция для сохранения структур
void SaveCurrentStructure(const string& currentType, const string& currentName, 
                         const vector<string>& tempData) {
    if (currentType == "ARRAY") {
        Array* arr = CreateArray();
        for (const string& item : tempData) {
            AppendArray(arr, item);
        }
        arrays[currentName] = arr;
    }
    else if (currentType == "SLIST") {
        SLList* list = CreateSLList();
        for (const string& item : tempData) {
            AddToTailSL(list, item);
        }
        slists[currentName] = list;
    }
    else if (currentType == "DLIST") {
        DLList* list = CreateDLList();
        for (const string& item : tempData) {
            AddToTailDL(list, item);
        }
        dlists[currentName] = list;
    }
    else if (currentType == "STACK") {
        Stack* stack = CreateStack();
        for (const string& item : tempData) {
            PushStack(stack, item);
        }
        stacks[currentName] = stack;
    }
    else if (currentType == "QUEUE") {
        Queue* queue = CreateQueue();
        for (const string& item : tempData) {
            Enqueue(queue, item);
        }
        queues[currentName] = queue;
    }
    else if (currentType == "TREE") {
        RBTree* tree = createRBTree();
        for (const string& item : tempData) {
            if (!item.empty()) {
                int value = stoi(item);
                insertRBTree(tree, value);
            }
        }
        trees[currentName] = tree;
    }
    else if (currentType == "SET") {
        Set* set = createSet();
        for (const string& item : tempData) {
            if (!item.empty()) {
                int value = stoi(item);
                setInsert(set, value);
            }
        }
        sets[currentName] = set;
    }
}

void LoadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Creating new database file: " << filename << endl;
        return;
    }

    string line;
    string currentType, currentName;
    vector<string> tempData;

    while (getline(file, line)) {
        if (line.empty()) continue;

        if (line[0] == '[' && line != "[END]") {
            // Начало новой структуры
            if (!currentType.empty() && !currentName.empty()) {
                // Сохраняем предыдущую структуру
                SaveCurrentStructure(currentType, currentName, tempData);
            }

            // Новая структура
            string descriptor = line.substr(1, line.length()-2);
            size_t dotPos = descriptor.find('.');
            if (dotPos != string::npos) {
                currentType = descriptor.substr(0, dotPos);
                currentName = descriptor.substr(dotPos + 1);
                tempData.clear();
            }
        }
        else if (line == "[END]") {
            // Конец текущей структуры
            if (!currentType.empty() && !currentName.empty()) {
                SaveCurrentStructure(currentType, currentName, tempData);
            }
            currentType.clear();
            currentName.clear();
            tempData.clear();
        }
        else {
            // Данные элемента
            tempData.push_back(line);
        }
    }

    file.close();
    cout << "Database loaded from " << filename << endl;
}

// Функции обработки запросов
// Функции обработки запросов
string ProcessQuery(const string& query) {
    vector<string> tokens;
    stringstream ss(query);
    string token;
    while (ss >> token) {
        tokens.push_back(token);
    }

    if (tokens.empty()) return "ERROR: Empty query";

    string command = tokens[0];
    // MPUSH - добавить в массив
    if (command == "MPUSH" && tokens.size() >= 3) {
        string arrayName = tokens[1];
        string value = tokens[2];
        
        if (arrays.find(arrayName) == arrays.end()) {
            arrays[arrayName] = CreateArray();
        }
        
        AppendArray(arrays[arrayName], value);
        return value;
    }
    // MGET - получить из массива по индексу
    else if (command == "MGET" && tokens.size() >= 3) {
        string arrayName = tokens[1];
        int index = stoi(tokens[2]);
        
        if (arrays.find(arrayName) == arrays.end()) {
            return "ERROR: Array not found";
        }
        
        try {
            return GetAtArray(arrays[arrayName], index);
        } catch (const exception& e) {
            return "ERROR: Index out of range";
        }
    }
     if (command == "MPUSH" && tokens.size() >= 3) {
        string arrayName = tokens[1];
        string value = tokens[2];
        
        if (arrays.find(arrayName) == arrays.end()) {
            arrays[arrayName] = CreateArray();
        }
        
        AppendArray(arrays[arrayName], value);
        return value;
    }
    // MSET - установить значение в массиве по индексу
    else if (command == "MSET" && tokens.size() >= 4) {
        string arrayName = tokens[1];
        int index = stoi(tokens[2]);
        string value = tokens[3];
        
        if (arrays.find(arrayName) == arrays.end()) {
            return "ERROR: Array not found";
        }
        
        try {
            SetAtArray(arrays[arrayName], index, value);
            return value;
        } catch (const exception& e) {
            return "ERROR: Index out of range";
        }
    }
    else if (command == "MREMOVE" && tokens.size() >= 3) {
        string arrayName = tokens[1];
        int index = stoi(tokens[2]);
        
        if (arrays.find(arrayName) == arrays.end()) {
            return "ERROR: Array not found";
        }
        
        try {
            RemoveAtArray(arrays[arrayName], index);
            return "Remove at index " + tokens[2] + " was successful";
        } catch (const exception& e) {
            return "ERROR: Index out of range";
        }
    }
    else if (command == "MINSERT" && tokens.size() >= 4) {
        string arrayName = tokens[1];
        int index = stoi(tokens[2]);
        string value = tokens[3];
        
        if (arrays.find(arrayName) == arrays.end()) {
            return "ERROR: Array not found";
        }
        
        try {
            InsertAtArray(arrays[arrayName], index, value);
            return value;
        } catch (const exception& e) {
            return "ERROR: Index out of range";
        }
    }

    // MSIZE - получить размер массива
    else if (command == "MSIZE" && tokens.size() >= 2) {
        string arrayName = tokens[1];
        
        if (arrays.find(arrayName) == arrays.end()) {
            return "ERROR: Array not found";
        }
        
        return to_string(arrays[arrayName]->size);
    }

    // MPOP - удалить последний элемент массива
    else if (command == "MPOP" && tokens.size() >= 2) {
        string arrayName = tokens[1];
        
        if (arrays.find(arrayName) == arrays.end()) {
            return "ERROR: Array not found";
        }
        
        Array* arr = arrays[arrayName];
        if (arr->size == 0) {
            return "ERROR: Array is empty";
        }
        
        string value = arr->data[arr->size - 1];
        RemoveAtArray(arr, arr->size - 1);
        return value;
    }
    // FPUSH - добавить в начало односвязного списка
    else if (command == "SLPUSH" && tokens.size() >= 3) {
        string listName = tokens[1];
        string value = tokens[2];
        
        if (slists.find(listName) == slists.end()) {
            slists[listName] = CreateSLList();
        }
        
        AddToHeadSL(slists[listName], value);
        return value;
    }

    // FPUSH_BACK - добавить в конец односвязного списка
    else if (command == "SLPUSH_BACK" && tokens.size() >= 3) {
        string listName = tokens[1];
        string value = tokens[2];
        
        if (slists.find(listName) == slists.end()) {
            slists[listName] = CreateSLList();
        }
        
        AddToTailSL(slists[listName], value);
        return value;
    }

    // FPOP - удалить из начала односвязного списка
    else if (command == "SLPOP" && tokens.size() >= 2) {
        string listName = tokens[1];
        
        if (slists.find(listName) == slists.end()) {
            return "ERROR: List not found";
        }
        
        SLList* list = slists[listName];
        if (list->head == nullptr) {
            return "ERROR: List is empty";
        }
        
        string value = list->head->value;
        RemoveHeadSL(list);
        return value;
    }

    // FPOP_BACK - удалить из конца односвязного списка
    else if (command == "SLPOP_BACK" && tokens.size() >= 2) {
        string listName = tokens[1];
        
        if (slists.find(listName) == slists.end()) {
            return "ERROR: List not found";
        }
        
        SLList* list = slists[listName];
        if (list->head == nullptr) {
            return "ERROR: List is empty";
        }
        
        // Если только один элемент
        if (list->head->next == nullptr) {
            string value = list->head->value;
            RemoveHeadSL(list);
            return value;
        }
        
        // Находим предпоследний элемент
        SLNode* current = list->head;
        while (current->next->next != nullptr) {
            current = current->next;
        }
        
        string value = current->next->value;
        delete current->next;
        current->next = nullptr;
        return value;
    }

    // FGET - найти значение в односвязном списке
    else if (command == "SLGET" && tokens.size() >= 3) {
        string listName = tokens[1];
        string value = tokens[2];
        
        if (slists.find(listName) == slists.end()) {
            return "ERROR: List not found";
        }
        
        SLNode* found = FindByValueSingly(slists[listName], value);
        return (found != nullptr) ? "FOUND" : "NOT_FOUND";
    }

    // FSIZE - получить размер односвязного списка
    else if (command == "SLSIZE" && tokens.size() >= 2) {
        string listName = tokens[1];
        
        if (slists.find(listName) == slists.end()) {
            return "ERROR: List not found";
        }
        
        int count = 0;
        SLNode* current = slists[listName]->head;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return to_string(count);
    }
    // LPUSH - добавить в начало двусвязного списка
    else if (command == "LPUSH" && tokens.size() >= 3) {
        string listName = tokens[1];
        string value = tokens[2];
        
        if (dlists.find(listName) == dlists.end()) {
            dlists[listName] = CreateDLList();
        }
        
        AddToHeadDL(dlists[listName], value);
        return value;
    }

    // LPUSH_BACK - добавить в конец двусвязного списка
    else if (command == "LPUSH_BACK" && tokens.size() >= 3) {
        string listName = tokens[1];
        string value = tokens[2];
        
        if (dlists.find(listName) == dlists.end()) {
            dlists[listName] = CreateDLList();
        }
        
        AddToTailDL(dlists[listName], value);
        return value;
    }

    // LPOP - удалить из начала двусвязного списка
    else if (command == "LPOP" && tokens.size() >= 2) {
        string listName = tokens[1];
        
        if (dlists.find(listName) == dlists.end()) {
            return "ERROR: List not found";
        }
        
        DLList* list = dlists[listName];
        if (list->head == nullptr) {
            return "ERROR: List is empty";
        }
        
        string value = list->head->value;
        RemoveHeadDL(list);
        return value;
    }

    // LPOP_BACK - удалить из конца двусвязного списка
    else if (command == "LPOP_BACK" && tokens.size() >= 2) {
        string listName = tokens[1];
        
        if (dlists.find(listName) == dlists.end()) {
            return "ERROR: List not found";
        }
        
        DLList* list = dlists[listName];
        if (list->head == nullptr) {
            return "ERROR: List is empty";
        }
        
        string value = list->tail->value;
        RemoveTailDL(list);
        return value;
    }

    // LGET - найти значение в двусвязном списке
    else if (command == "LGET" && tokens.size() >= 3) {
        string listName = tokens[1];
        string value = tokens[2];
        
        if (dlists.find(listName) == dlists.end()) {
            return "ERROR: List not found";
        }
        
        DLNode* found = FindByValueDL(dlists[listName], value);
        return (found != nullptr) ? "FOUND" : "NOT_FOUND";
    }

    // LSIZE - получить размер двусвязного списка
    else if (command == "LSIZE" && tokens.size() >= 2) {
        string listName = tokens[1];
        
        if (dlists.find(listName) == dlists.end()) {
            return "ERROR: List not found";
        }
        
        int count = 0;
        DLNode* current = dlists[listName]->head;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return to_string(count);
    }
    // SPUSH - добавить в стек
    else if (command == "SPUSH" && tokens.size() >= 3) {
        string stackName = tokens[1];
        string value = tokens[2];
        
        if (stacks.find(stackName) == stacks.end()) {
            stacks[stackName] = CreateStack();
        }
        
        PushStack(stacks[stackName], value);
        return value;
    }
    // SPOP - удалить из стека
    else if (command == "SPOP" && tokens.size() >= 2) {
        string stackName = tokens[1];
        
        if (stacks.find(stackName) == stacks.end()) {
            return "ERROR: Stack not found";
        }
        
        Stack* stack = stacks[stackName];
        if (IsEmptyStack(stack)) {
            return "ERROR: Stack is empty";
        }
        
        string value = PopStack(stack);
        return value;
    }
    // STOP - посмотреть верхний элемент стека (без удаления)
    else if (command == "STOP" && tokens.size() >= 2) {
        string stackName = tokens[1];
        
        if (stacks.find(stackName) == stacks.end()) {
            return "ERROR: Stack not found";
        }
        
        Stack* stack = stacks[stackName];
        if (IsEmptyStack(stack)) {
            return "ERROR: Stack is empty";
        }
        
        return stack->top->data;
    }
    // SSIZE - получить размер стека
    else if (command == "SSIZE" && tokens.size() >= 2) {
        string stackName = tokens[1];
        
        if (stacks.find(stackName) == stacks.end()) {
            return "ERROR: Stack not found";
        }
        
        int count = 0;
        StackNode* current = stacks[stackName]->top;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return to_string(count);
    }
    // QPUSH - добавить в очередь
    else if (command == "QPUSH" && tokens.size() >= 3) {
        string queueName = tokens[1];
        string value = tokens[2];
        
        if (queues.find(queueName) == queues.end()) {
            queues[queueName] = CreateQueue();
        }
        
        Enqueue(queues[queueName], value);
        return value;
    }
    // QPOP - удалить из очереди
    else if (command == "QPOP" && tokens.size() >= 2) {
        string queueName = tokens[1];
        
        if (queues.find(queueName) == queues.end()) {
            return "ERROR: Queue not found";
        }
        
        Queue* queue = queues[queueName];
        if (IsEmptyQueue(queue)) {
            return "ERROR: Queue is empty";
        }
        
        string value = Dequeue(queue);
        return value;
    }
    // QFRONT - посмотреть первый элемент очереди (без удаления)
    else if (command == "QFRONT" && tokens.size() >= 2) {
        string queueName = tokens[1];
        
        if (queues.find(queueName) == queues.end()) {
            return "ERROR: Queue not found";
        }
        
        Queue* queue = queues[queueName];
        if (IsEmptyQueue(queue)) {
            return "ERROR: Queue is empty";
        }
        
        return queue->front->data;
    }
    else if (command == "QSIZE" && tokens.size() >= 2) {
        string queueName = tokens[1];
        
        if (queues.find(queueName) == queues.end()) {
            return "ERROR: Queue not found";
        }
        
        int count = 0;
        QueueNode* current = queues[queueName]->front;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return to_string(count);
    }
    else if (command == "MPRINT" && tokens.size() >= 2) {
        string arrayName = tokens[1];
        
        if (arrays.find(arrayName) == arrays.end()) {
            return "ERROR: Array not found";
        }
        
        Array* arr = arrays[arrayName];
        if (arr->size == 0) {
            return "Array '" + arrayName + "' is empty";
        }
        
        stringstream ss;
        ss << "Array '" + arrayName + "' (" << arr->size << " elements): [";
        for (int i = 0; i < arr->size; i++) 
        {
            ss << arr->data[i];
            if (i < arr->size - 1) ss << ", ";
        }
        ss << "]";
        return ss.str();
    }
    else if (command == "LLPRINT" && tokens.size() >= 2) {
        string listName = tokens[1];
        
        if (slists.find(listName) == slists.end()) {
            return "ERROR: Singly linked list not found";
        }
        
        SLList* list = slists[listName];
        if (list->head == nullptr) {
            return "Singly linked list '" + listName + "' is empty";
        }
        
        stringstream ss;
        ss << "Singly linked list '" + listName + "': ";
        SLNode* current = list->head;
        while (current != nullptr) {
            ss << current->value;
            if (current->next != nullptr) ss << " -> ";
            current = current->next;
        }
        return ss.str();
    }
    else if (command == "DLPRINT" && tokens.size() >= 2) {
        string listName = tokens[1];
        
        if (dlists.find(listName) == dlists.end()) {
            return "ERROR: Doubly linked list not found";
        }
        
        DLList* list = dlists[listName];
        if (list->head == nullptr) {
            return "Doubly linked list '" + listName + "' is empty";
        }
        
        stringstream ss;
        ss << "Doubly linked list '" + listName + "': ";
        DLNode* current = list->head;
        while (current != nullptr) {
            ss << current->value;
            if (current->next != nullptr) ss << " <-> ";
            current = current->next;
        }
        return ss.str();
    }
    else if (command == "SPRINT" && tokens.size() >= 2) {
        string stackName = tokens[1];
        
        if (stacks.find(stackName) == stacks.end()) {
            return "ERROR: Stack not found";
        }
        
        Stack* stack = stacks[stackName];
        if (IsEmptyStack(stack)) {
            return "Stack '" + stackName + "' is empty";
        }
        
        stringstream ss;
        ss << "Stack '" + stackName + "' (top to bottom): ";
        
        // Создаем временный стек для обхода
        Stack* temp = CreateStack();
        StackNode* current = stack->top;
        while (current != nullptr) {
            PushStack(temp, current->data);
            current = current->next;
        }
        
        current = temp->top;
        while (current != nullptr) {
            ss << current->data;
            if (current->next != nullptr) ss << " | ";
            current = current->next;
        }
        
        DestroyStack(temp);
        return ss.str();
    }
    else if (command == "QPRINT" && tokens.size() >= 2) {
        string queueName = tokens[1];
        
        if (queues.find(queueName) == queues.end()) {
            return "ERROR: Queue not found";
        }
        
        Queue* queue = queues[queueName];
        if (IsEmptyQueue(queue)) {
            return "Queue '" + queueName + "' is empty";
        }
        
        stringstream ss;
        ss << "Queue '" + queueName + "' (front to rear): ";
        QueueNode* current = queue->front;
        while (current != nullptr) {
            ss << current->data;
            if (current->next != nullptr) ss << " -> ";
            current = current->next;
        }
        return ss.str();
    }
    else if (command == "DLPRINT_BACKWARD" && tokens.size() >= 2) {
        string listName = tokens[1];
        if (dlists.find(listName) == dlists.end()) {
            return "ERROR: Doubly linked list not found";
        }
        PrintDLBackward(dlists[listName]);
        return "OK";
    }
    else if (command == "TINSERT" && tokens.size() >= 3) 
    {
        string treeName = tokens[1];
        int value = stoi(tokens[2]);
        
        if (trees.find(treeName) == trees.end()) 
        {
            trees[treeName] = createRBTree();
        }
        
        insertRBTree(trees[treeName], value);
        return to_string(value);
    }
    else if (command == "TDELETE" && tokens.size() >= 3) 
    {
        string treeName = tokens[1];
        int value = stoi(tokens[2]);
        
        if (trees.find(treeName) == trees.end()) 
        {
            return "ERROR: Tree not found";
        }
        
        try {
            deleteRBTree(trees[treeName], value);
            return to_string(value);
        } catch (const exception& e) {
            return "ERROR: Value not found in tree";
        }
    }
    else if (command == "TFIND" && tokens.size() >= 3) {
        string treeName = tokens[1];
        int value = stoi(tokens[2]);
        
        if (trees.find(treeName) == trees.end()) {
            return "ERROR: Tree not found";
        }
        
        RBTreeNode* found = findRBTree(trees[treeName], value);
        return (found != trees[treeName]->nil) ? "FOUND" : "NOT_FOUND";
    }
    else if (command == "TPRINT" && tokens.size() >= 2) {
        string treeName = tokens[1];
        
        if (trees.find(treeName) == trees.end()) {
            return "ERROR: Tree not found";
        }
        
        printTree(trees[treeName]);
        return "OK";
    }
// В функции LoadFromFile множества будут автоматически загружаться через SaveCurrentStructure

// В функции ProcessQuery добавляем команды для работы с множествами:

// SETINSERT - добавить элемент в множество
    else if (command == "SETINSERT" && tokens.size() >= 3) {
        string setName = tokens[1];
        int value = stoi(tokens[2]);
        
        if (sets.find(setName) == sets.end()) {
            sets[setName] = createSet();
        }
        
        setInsert(sets[setName], value);
        return to_string(value);
    }

    // SETREMOVE - удалить элемент из множества
    else if (command == "SETREMOVE" && tokens.size() >= 3) {
        string setName = tokens[1];
        int value = stoi(tokens[2]);
        
        if (sets.find(setName) == sets.end()) {
            return "ERROR: Set not found";
        }
        
        setErase(sets[setName], value);
        return to_string(value);
    }

    // SETCONTAINS - проверить наличие элемента в множестве
    else if (command == "SETCONTAINS" && tokens.size() >= 3) {
        string setName = tokens[1];
        int value = stoi(tokens[2]);
        
        if (sets.find(setName) == sets.end()) {
            return "ERROR: Set not found";
        }
        
        bool found = setFind(sets[setName], value);
        return found ? "TRUE" : "FALSE";
    }

    // SETSIZE - получить размер множества
    else if (command == "SETSIZE" && tokens.size() >= 2) {
        string setName = tokens[1];
        
        if (sets.find(setName) == sets.end()) {
            return "ERROR: Set not found";
        }
        
        // Нужно добавить функцию setSize в set.h/set.cpp
        // Временно используем обход дерева для подсчета
        int count = 0;
        function<void(RBTreeNode*)> countNodes = [&](RBTreeNode* node) {
            if (node != sets[setName]->tree->nil) {
                countNodes(node->left);
                count++;
                countNodes(node->right);
            }
        };
        countNodes(sets[setName]->tree->root);
        return to_string(count);
    }

    // SETPRINT - вывести все элементы множества
    else if (command == "SETPRINT" && tokens.size() >= 2) {
        string setName = tokens[1];
        
        if (sets.find(setName) == sets.end()) {
            return "ERROR: Set not found";
        }
        
        Set* set = sets[setName];
        if (setIsEmpty(set)) {
            return "Set '" + setName + "' is empty";
        }
        
        stringstream ss;
        ss << "Set '" + setName + "': {";
        
        vector<int> values;
        function<void(RBTreeNode*)> inOrder = [&](RBTreeNode* node) {
            if (node != set->tree->nil) {
                inOrder(node->left);
                values.push_back(node->data);
                inOrder(node->right);
            }
        };
        
        inOrder(set->tree->root);
        for (size_t i = 0; i < values.size(); i++) {
            ss << values[i];
            if (i < values.size() - 1) ss << ", ";
        }
        ss << "}";
        return ss.str();
    }

    // SETUNION - объединение множеств
    else if (command == "SETUNION" && tokens.size() >= 4) {
        string setName1 = tokens[1];
        string setName2 = tokens[2];
        string resultName = tokens[3];
        
        if (sets.find(setName1) == sets.end() || sets.find(setName2) == sets.end()) {
            return "ERROR: One or both sets not found";
        }
        
        Set* result = createSet();
        
        // Добавляем все элементы из первого множества
        function<void(RBTreeNode*)> addFromFirst = [&](RBTreeNode* node) {
            if (node != sets[setName1]->tree->nil) {
                addFromFirst(node->left);
                setInsert(result, node->data);
                addFromFirst(node->right);
            }
        };

        function<void(RBTreeNode*)> addFromSecond = [&](RBTreeNode* node) {
            if (node != sets[setName2]->tree->nil) {
                addFromSecond(node->left);
                setInsert(result, node->data);
                addFromSecond(node->right);
            }
        };
        
        addFromFirst(sets[setName1]->tree->root);
        addFromSecond(sets[setName2]->tree->root);
        
        sets[resultName] = result;
        return "Union created as '" + resultName + "'";
    }
    else if (command == "SETDIFF" && tokens.size() >= 4) {
        string setName1 = tokens[1];
        string setName2 = tokens[2];
        string resultName = tokens[3];
        
        if (sets.find(setName1) == sets.end() || sets.find(setName2) == sets.end()) {
            return "ERROR: One or both sets not found";
        }
        
        Set* result = createSet();
        
        // Добавляем элементы из первого множества, которых нет во втором
        function<void(RBTreeNode*)> difference = [&](RBTreeNode* node) {
            if (node != sets[setName1]->tree->nil) {
                difference(node->left);
                if (!setFind(sets[setName2], node->data)) {
                    setInsert(result, node->data);
                }
                difference(node->right);
            }
        };
        
        difference(sets[setName1]->tree->root);
        sets[resultName] = result;
        return "Difference created as '" + resultName + "'";
    }
    else if (command == "LIST") {
        stringstream ss;
        ss << "Existing structures:" << endl;
        
        if (!arrays.empty()) {
            ss << "Arrays: ";
            for (const auto& pair : arrays) {
                ss << pair.first << "(" << pair.second->size << ") ";
            }
            ss << endl;
        }
        
        if (!slists.empty()) {
            ss << "Singly linked lists: ";
            for (const auto& pair : slists) {
                int size = 0;
                SLNode* current = pair.second->head;
                while (current != nullptr) {
                    size++;
                    current = current->next;
                }
                ss << pair.first << "(" << size << ") ";
            }
            ss << endl;
        }
        
        if (!dlists.empty()) {
            ss << "Doubly linked lists: ";
            for (const auto& pair : dlists) {
                int size = 0;
                DLNode* current = pair.second->head;
                while (current != nullptr) {
                    size++;
                    current = current->next;
                }
                ss << pair.first << "(" << size << ") ";
            }
            ss << endl;
        }
        
        if (!stacks.empty()) {
            ss << "Stacks: ";
            for (const auto& pair : stacks) {
                int size = 0;
                StackNode* current = pair.second->top;
                while (current != nullptr) {
                    size++;
                    current = current->next;
                }
                ss << pair.first << "(" << size << ") ";
            }
            ss << endl;
        }
        
        if (!queues.empty()) {
            ss << "Queues: ";
            for (const auto& pair : queues) {
                int size = 0;
                QueueNode* current = pair.second->front;
                while (current != nullptr) {
                    size++;
                    current = current->next;
                }
                ss << pair.first << "(" << size << ") ";
            }
            ss << endl;
        }

        if (!trees.empty()) {
            ss << "Trees: ";
            for (const auto& pair : trees) {
                // Подсчет элементов в дереве
                int size = 0;
                function<void(RBTreeNode*)> countNodes = [&](RBTreeNode* node) {
                    if (node != pair.second->nil) {
                        countNodes(node->left);
                        size++;
                        countNodes(node->right);
                    }
                };
                countNodes(pair.second->root);
                ss << pair.first << "(" << size << ") ";
            }
            ss << endl;
        }

        if (!sets.empty()) {
            ss << "Sets: ";
            for (const auto& pair : sets) {
                int size = 0;
                function<void(RBTreeNode*)> countNodes = [&](RBTreeNode* node) {
                    if (node != pair.second->tree->nil) {
                        countNodes(node->left);
                        size++;
                        countNodes(node->right);
                    }
                };
                countNodes(pair.second->tree->root);
                ss << pair.first << "(" << size << ") ";
            }
            ss << endl;
        }
        
        if (arrays.empty() && slists.empty() && dlists.empty() && stacks.empty() && queues.empty() && trees.empty() && sets.empty()) {
            return "No structures found";
        }
        
        return ss.str();
    }

    return "ERROR: Unknown command or invalid parameters";
}

// Очистка памяти
void Cleanup() {
    for (auto& pair : arrays) {
        DestroyArray(pair.second);
    }
    for (auto& pair : slists) {
        DestroySLList(pair.second);
    }
    for (auto& pair : dlists) {
        DestroyDLList(pair.second);
    }
    for (auto& pair : stacks) {
        DestroyStack(pair.second);
    }
    for (auto& pair : queues) {
        DestroyQueue(pair.second);
    }
    for (auto& pair : trees) {
        destroyRBTree(pair.second);
    }
    for(auto& pair: sets){
        destroySet(pair.second);
    }
}

int main(int argc, char* argv[]) {

    string filename;
    string query;

    // Парсинг аргументов командной строки
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "--file" && i + 1 < argc) {
            filename = argv[++i];
        } else if (arg == "--query" && i + 1 < argc) {
            query = argv[++i];
        }
    }

    if (filename.empty()) {
        cerr << "Usage: " << argv[0] << " --file <filename> --query '<query>'" << endl;
        return 1;
    }

    if (query.empty()) {
        cerr << "Error: No query provided" << endl;
        return 1;
    }

    try {
        // Загрузка данных из файла
        LoadFromFile(filename);
        
        // Выполнение запроса
        string result = ProcessQuery(query);
        cout << "-> " << result << endl;
        
        // Сохранение изменений в файл
        SaveToFile(filename);
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        Cleanup();
        return 1;
    }

    Cleanup();
    return 0;
}