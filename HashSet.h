#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <functional>
#include <sstream>
#include <cstring>
#include <algorithm>
#include "ForwardList.h" 

// Класс для реализации множества на основе хеш-таблицы
class MyHashSet {
private:
    static const size_t INITIAL_BUCKET_COUNT = 16;
    static const double LOAD_FACTOR_THRESHOLD;
    
    std::vector<ForwardList*> buckets;  
    size_t itemCount;
    
    // Хеш-функция для строк
    size_t hash(const std::string& key) const {
        std::hash<std::string> hasher;
        return hasher(key) % buckets.size();
    }
    
    // Рехеширование при необходимости
    void rehash() {
        if ((double)itemCount / buckets.size() < LOAD_FACTOR_THRESHOLD) {
            return;
        }
        
        size_t newSize = buckets.size() * 2;
        std::vector<ForwardList*> newBuckets(newSize);
        
        // Инициализируем новые бакеты
        for (size_t i = 0; i < newSize; i++) {
            newBuckets[i] = createFL();
        }
        
        // Перемещаем элементы в новые бакеты
        for (auto& bucket : buckets) {
            FNode* current = bucket->head;
            while (current) {
                std::hash<std::string> hasher;
                size_t newIndex = hasher(current->key) % newSize;
                pushBackFL(newBuckets[newIndex], current->key);
                current = current->next;
            }
        }
        
        // Удаляем старые бакеты и заменяем на новые
        for (auto& bucket : buckets) {
            deleteFL(bucket);
        }
        buckets = std::move(newBuckets);
    }

public:
    MyHashSet() : itemCount(0) {
        buckets.resize(INITIAL_BUCKET_COUNT);
        for (size_t i = 0; i < INITIAL_BUCKET_COUNT; i++) {
            buckets[i] = createFL();
        }
    }
    
    ~MyHashSet() {
        for (auto& bucket : buckets) {
            deleteFL(bucket);
        }
    }
    
    // Добавление элемента (SETADD)
    bool add(const std::string& item) {
        size_t index = hash(item);
        auto& bucket = buckets[index];
        
        // Проверяем, нет ли уже такого элемента
        FNode* found = findByValueFL(bucket, item);
        if (found != nullptr) {
            return false; // Элемент уже существует
        }
        
        pushBackFL(bucket, item);
        itemCount++;
        
        rehash(); // Проверяем необходимость рехеширования
        return true;
    }
    
    // Удаление элемента (SETDEL)
    bool remove(const std::string& item) {
        size_t index = hash(item);
        auto& bucket = buckets[index];
        
        bool removed = removeByValueFL(bucket, item);
        if (removed) {
            itemCount--;
        }
        return removed;
    }
    
    // Проверка наличия элемента (SET_AT)
    bool contains(const std::string& item) const {
        size_t index = hash(item);
        const auto& bucket = buckets[index];
        
        return findByValueFL(bucket, item) != nullptr;
    }
    
    // Получение всех элементов
    std::vector<std::string> getAll() const {
        std::vector<std::string> result;
        result.reserve(itemCount);
        
        for (const auto& bucket : buckets) {
            FNode* current = bucket->head;
            while (current) {
                result.push_back(current->key);
                current = current->next;
            }
        }
        
        return result;
    }
    
    // Количество элементов
    size_t size() const {
        return itemCount;
    }
    
    // Очистка множества
    void clear() {
        for (auto& bucket : buckets) {
            // Удаляем текущий список
            deleteFL(bucket);
            // Создаем новый пустой список
            bucket = createFL();
        }
        itemCount = 0;
    }
};

// Инициализация статической константы
const double MyHashSet::LOAD_FACTOR_THRESHOLD = 0.75;

// Функция для чтения множества из файла
MyHashSet readSetFromFile(const std::string& filename) {
    MyHashSet set;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        return set;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string item;
        while (iss >> item) {
            set.add(item);
        }
    }
    
    file.close();
    return set;
}

// Функция для записи множества в файл
void writeSetToFile(const MyHashSet& set, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening file for writing: " << filename << std::endl;
        return;
    }
    
    auto allItems = set.getAll();
    for (size_t i = 0; i < allItems.size(); i++) {
        file << allItems[i];
        if (i != allItems.size() - 1) {
            file << " ";
        }
    }
    
    file.close();
}

// Функция для обработки запроса
void processQuery(MyHashSet& set, const std::string& query) {
    std::istringstream queryStream(query);
    std::string command, element;
    queryStream >> command >> element;
    
    if (command == "SETADD") {
        if (set.add(element)) {
            std::cout << "Element '" << element << "' added to set." << std::endl;
        } else {
            std::cout << "Element '" << element << "' already exists in set." << std::endl;
        }
    } else if (command == "SETDEL") {
        if (set.remove(element)) {
            std::cout << "Element '" << element << "' removed from set." << std::endl;
        } else {
            std::cout << "Element '" << element << "' not found in set." << std::endl;
        }
    } else if (command == "SET_AT") {
        if (set.contains(element)) {
            std::cout << "Element '" << element << "' is in set." << std::endl;
        } else {
            std::cout << "Element '" << element << "' is NOT in set." << std::endl;
        }
    } else {
        std::cerr << "Unknown command: " << command << std::endl;
    }
}

int HashSetControl(int argc, char* argv[]) {
    if (argc != 5) {
        std::cerr << "Usage: " << argv[0] << " --file <filename> --query <query>" << std::endl;
        return 1;
    }
    
    std::string filename, query;
    for (int i = 1; i < argc; i += 2) {
        if (strcmp(argv[i], "--file") == 0) {
            filename = argv[i + 1];
        } else if (strcmp(argv[i], "--query") == 0) {
            query = argv[i + 1];
        }
    }
    
    if (filename.empty() || query.empty()) {
        std::cerr << "Invalid arguments." << std::endl;
        return 1;
    }
    
    // Чтение множества из файла
    MyHashSet dataSet = readSetFromFile(filename);
    std::cout << "Loaded " << dataSet.size() << " items from file." << std::endl;
    
    // Обработка запроса
    processQuery(dataSet, query);
    
    // Запись обновленного множества обратно в файл
    writeSetToFile(dataSet, filename);
    std::cout << "Set saved to file." << std::endl;
    
    return 0;
}

int HashSet() {
    std::cout << "=== Testing MyHashSet ===" << std::endl;
    
    MyHashSet testSet;
    
    // Тест 1: Добавление элементов
    std::cout << "\n1. Testing ADD operations:" << std::endl;
    std::vector<std::string> items = {"apple", "banana", "orange", "apple", "grape", "banana"};
    
    for (const auto& item : items) {
        if (testSet.add(item)) {
            std::cout << "  Added: " << item << std::endl;
        } else {
            std::cout << "  Failed (duplicate): " << item << std::endl;
        }
    }
    
    // Тест 2: Проверка размера
    std::cout << "\n2. Set size: " << testSet.size() << " (expected: 4)" << std::endl;
    
    // Тест 3: Проверка наличия элементов
    std::cout << "\n3. Testing CONTAINS:" << std::endl;
    std::cout << "  Contains 'apple': " << (testSet.contains("apple") ? "YES" : "NO") << std::endl;
    std::cout << "  Contains 'pear': " << (testSet.contains("pear") ? "YES" : "NO") << std::endl;
    
    // Тест 4: Получение всех элементов
    std::cout << "\n4. All elements:" << std::endl;
    auto allItems = testSet.getAll();
    for (const auto& item : allItems) {
        std::cout << "  " << item << std::endl;
    }
    
    // Тест 5: Удаление элементов
    std::cout << "\n5. Testing DELETE operations:" << std::endl;
    std::cout << "  Remove 'banana': " << (testSet.remove("banana") ? "SUCCESS" : "FAILED") << std::endl;
    std::cout << "  Remove 'pear': " << (testSet.remove("pear") ? "SUCCESS" : "FAILED") << std::endl;
    std::cout << "  New size: " << testSet.size() << std::endl;
    
    // Тест 6: Работа с файлами
    std::cout << "\n6. Testing file operations:" << std::endl;
    std::string testFile = "test_set.txt";
    
    // Запись в файл
    writeSetToFile(testSet, testFile);
    std::cout << "  Written to file: " << testFile << std::endl;
    
    // Чтение из файла
    MyHashSet loadedSet = readSetFromFile(testFile);
    std::cout << "  Loaded from file: " << loadedSet.size() << " items" << std::endl;
    
    // Тест 7: Очистка
    std::cout << "\n7. Testing CLEAR:" << std::endl;
    testSet.clear();
    std::cout << "  Size after clear: " << testSet.size() << std::endl;
    
    // Тест 8: Процессинг запросов
    std::cout << "\n8. Testing query processing:" << std::endl;
    MyHashSet querySet;
    processQuery(querySet, "SETADD first");
    processQuery(querySet, "SETADD second");
    processQuery(querySet, "SETADD first"); // Дубликат
    processQuery(querySet, "SET_AT second");
    processQuery(querySet, "SET_AT third");
    processQuery(querySet, "SETDEL second");
    processQuery(querySet, "SETDEL third"); // Не существует
    
    std::cout << "\n=== Test completed ===" << std::endl;
    
    return 0;
}

