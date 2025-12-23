#pragma once
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Класс для пары ключ-значение
struct KeyValue {
    int key;
    int value;
    bool occupied;
    
    KeyValue() : key(0), value(0), occupied(false) {}
};

// Самописная хеш-таблица (упрощенный unordered_map)
class MyHashMap {
private:
    static const int INITIAL_SIZE = 1000037; // простое число больше 10^6
    vector<KeyValue> table;
    int itemCount;
    
    // Простая хеш-функция
    size_t hash(int key) const {
        return key % table.size();
    }
    
    // Линейное пробирование
    size_t findPosition(int key) const {
        size_t index = hash(key);
        size_t start = index;
        
        while (table[index].occupied) {
            if (table[index].key == key) {
                return index;
            }
            index = (index + 1) % table.size();
            if (index == start) { // обошли всю таблицу
                break;
            }
        }
        
        return index; // пустая позиция или позиция для вставки
    }

public:
    MyHashMap() : table(INITIAL_SIZE), itemCount(0) {}
    
    // Вставка или обновление значения
    void insert(int key, int value) {
        size_t pos = findPosition(key);
        
        if (table[pos].occupied && table[pos].key == key) {
            // Ключ уже существует - обновляем значение если новое больше
            if (value > table[pos].value) {
                table[pos].value = value;
            }
        } else {
            // Вставляем новый ключ
            table[pos].key = key;
            table[pos].value = value;
            table[pos].occupied = true;
            itemCount++;
        }
    }
    
    // Проверка наличия ключа
    bool contains(int key) const {
        size_t pos = findPosition(key);
        return table[pos].occupied && table[pos].key == key;
    }
    
    // Получение значения по ключу
    int get(int key) const {
        size_t pos = findPosition(key);
        if (table[pos].occupied && table[pos].key == key) {
            return table[pos].value;
        }
        return 0; // или выбросить исключение
    }
    
    // Получение всех пар ключ-значение
    vector<pair<int, int>> getAll() const {
        vector<pair<int, int>> result;
        result.reserve(itemCount);
        
        for (const auto& entry : table) {
            if (entry.occupied) {
                result.emplace_back(entry.key, entry.value);
            }
        }
        
        return result;
    }
    
    // Количество элементов
    int size() const {
        return itemCount;
    }
};

int MapHash() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    
    // Используем самописную хеш-таблицу
    MyHashMap widthToMaxHeight;
    
    for (int i = 0; i < N; i++) {
        int w, h;
        cin >> w >> h;
        
        if (!widthToMaxHeight.contains(w)) {
            widthToMaxHeight.insert(w, h);
        } else {
            int currentMax = widthToMaxHeight.get(w);
            if (h > currentMax) {
                widthToMaxHeight.insert(w, h);
            }
        }
    }
    
    // Получаем все пары (ширина, макс.высота)
    auto blocks = widthToMaxHeight.getAll();
    
    // Сортируем по ширине по убыванию
    sort(blocks.begin(), blocks.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.first > b.first;
    });
    
    // Суммируем высоты
    long long totalHeight = 0;
    for (const auto& block : blocks) {
        totalHeight += block.second;
    }
    
    cout << totalHeight << "\n";
    
    return 0;
}
