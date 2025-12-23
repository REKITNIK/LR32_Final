#include <iostream>
#include <vector>
#include <list>
#include <functional>
#include <stdexcept>
#include <cmath>

template<typename KeyType, typename ValueType>
class HashMap {
private:
    struct Entry {
        KeyType key;
        ValueType value;
        bool occupied;
        
        Entry() : occupied(false) {}
        Entry(const KeyType& k, const ValueType& v) : key(k), value(v), occupied(true) {}
    };
    
    std::vector<Entry> table;
    size_t itemCount;
    static constexpr double LOAD_FACTOR_THRESHOLD = 0.9;  // Добавлено constexpr
    
    // Хеш-функция для ключа
    size_t hash(const KeyType& key) const {
        std::hash<KeyType> hasher;
        return hasher(key) % table.size();
    }
    
    // Поиск позиции для ключа (метод линейного пробирования)
    size_t findPosition(const KeyType& key) const {
        size_t index = hash(key);
        size_t start = index;
        size_t probe = 0;
        
        while (table[index].occupied) {
            if (table[index].key == key) {
                return index;
            }
            probe++;
            index = (start + probe) % table.size();
            if (index == start) {
                break; // Обошли всю таблицу
            }
        }
        
        return index;
    }
    
    // Рехеширование таблицы
    void rehash() {
        std::cout << "Rehashing: table size " << table.size() 
                  << ", items " << itemCount 
                  << ", load factor " << (double)itemCount / table.size() << std::endl;
        
        // Сохраняем старые данные
        std::vector<Entry> oldTable = std::move(table);
        
        // Создаем новую таблицу в 2 раза больше
        size_t newSize = oldTable.size() * 2;
        if (newSize == 0) newSize = 16; // Начальный размер
        
        table.resize(newSize);
        itemCount = 0;
        
        // Заполняем таблицу новыми значениями
        for (const auto& entry : oldTable) {
            if (entry.occupied) {
                insert(entry.key, entry.value);
            }
        }
        
        std::cout << "Rehashing complete. New table size: " << table.size() << std::endl;
    }

public:
    // Конструкторы
    HashMap(size_t initialSize = 16) : table(initialSize), itemCount(0) {
        if (initialSize == 0) {
            throw std::invalid_argument("Initial size must be greater than 0");
        }
    }
    
    // Вставка элемента
    bool insert(const KeyType& key, const ValueType& value) {
        // Проверяем необходимость рехеширования
        if (table.size() > 0 && (double)itemCount / table.size() >= LOAD_FACTOR_THRESHOLD) {
            rehash();
        }
        
        size_t pos = findPosition(key);
        
        if (table[pos].occupied && table[pos].key == key) {
            // Ключ уже существует - обновляем значение
            table[pos].value = value;
            return false;
        }
        
        // Вставляем новый элемент
        table[pos] = Entry(key, value);
        itemCount++;
        return true;
    }
    
    // Поиск элемента
    ValueType* find(const KeyType& key) {
        if (table.empty()) return nullptr;
        
        size_t pos = findPosition(key);
        if (table[pos].occupied && table[pos].key == key) {
            return &table[pos].value;
        }
        return nullptr;
    }
    
    // Удаление элемента
    bool erase(const KeyType& key) {
        if (table.empty()) return false;
        
        size_t pos = findPosition(key);
        if (table[pos].occupied && table[pos].key == key) {
            table[pos].occupied = false;
            itemCount--;
            
            // Можно также пометить как удаленный (tombstone) для правильной работы пробирования
            // В простой реализации можно очистить полностью, но это нарушит цепочки пробирования
            return true;
        }
        return false;
    }
    
    // Проверка наличия ключа
    bool contains(const KeyType& key) const {
        if (table.empty()) return false;
        
        size_t pos = findPosition(key);
        return table[pos].occupied && table[pos].key == key;
    }
    
    // Получение значения по ключу
    ValueType& operator[](const KeyType& key) {
        if (table.empty()) {
            table.resize(16);
        }
        
        // Проверяем необходимость рехеширования
        if ((double)itemCount / table.size() >= LOAD_FACTOR_THRESHOLD) {
            rehash();
        }
        
        size_t pos = findPosition(key);
        
        if (!table[pos].occupied || table[pos].key != key) {
            table[pos] = Entry(key, ValueType());
            itemCount++;
        }
        
        return table[pos].value;
    }
    
    // Получение всех ключей
    std::vector<KeyType> keys() const {
        std::vector<KeyType> result;
        result.reserve(itemCount);
        
        for (const auto& entry : table) {
            if (entry.occupied) {
                result.push_back(entry.key);
            }
        }
        
        return result;
    }
    
    // Получение всех пар ключ-значение
    std::vector<std::pair<KeyType, ValueType>> items() const {
        std::vector<std::pair<KeyType, ValueType>> result;
        result.reserve(itemCount);
        
        for (const auto& entry : table) {
            if (entry.occupied) {
                result.emplace_back(entry.key, entry.value);
            }
        }
        
        return result;
    }
    
    // Размер таблицы (количество элементов)
    size_t size() const {
        return itemCount;
    }
    
    // Емкость таблицы
    size_t capacity() const {
        return table.size();
    }
    
    // Коэффициент заполнения
    double loadFactor() const {
        if (table.empty()) return 0.0;
        return (double)itemCount / table.size();
    }
    
    // Очистка таблицы
    void clear() {
        for (auto& entry : table) {
            entry.occupied = false;
        }
        itemCount = 0;
    }
    
    // Проверка, пуста ли таблица
    bool empty() const {
        return itemCount == 0;
    }
    
    // Печать статистики
    void printStats() const {
        std::cout << "Hash Table Statistics:" << std::endl;
        std::cout << "  Size: " << size() << std::endl;
        std::cout << "  Capacity: " << capacity() << std::endl;
        std::cout << "  Load Factor: " << loadFactor() * 100 << "%" << std::endl;
        std::cout << "  Threshold: " << LOAD_FACTOR_THRESHOLD * 100 << "%" << std::endl;
    }
};

// Тестирование
int HashMapTest() {
    HashMap<int, std::string> map;
    
    // Вставляем элементы до срабатывания рехеширования
    std::cout << "Inserting elements..." << std::endl;
    for (int i = 0; i < 20; i++) {
        map.insert(i, "Value" + std::to_string(i));
        std::cout << "Inserted key " << i << ", load factor: " << map.loadFactor() << std::endl;
        
        if (map.loadFactor() >= 0.9) {
            std::cout << "Load factor reached threshold!" << std::endl;
        }
    }
    
    map.printStats();
    
    // Проверяем поиск
    std::cout << "\nSearching for keys:" << std::endl;
    for (int i = 0; i < 5; i++) {
        auto* value = map.find(i);
        if (value) {
            std::cout << "Key " << i << ": " << *value << std::endl;
        } else {
            std::cout << "Key " << i << ": not found" << std::endl;
        }
    }
    
    // Использование оператора []
    std::cout << "\nUsing operator[]:" << std::endl;
    map[100] = "Value100";
    std::cout << "map[100] = " << map[100] << std::endl;
    
    // Получение всех ключей
    std::cout << "\nAll keys:" << std::endl;
    auto allKeys = map.keys();
    for (const auto& key : allKeys) {
        std::cout << key << " ";
    }
    std::cout << std::endl;
    
    return 0;
}
