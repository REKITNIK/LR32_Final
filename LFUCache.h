#ifndef LFU_H
#define LFU_H

#include <cstdint>
#include <memory>
#include <unordered_map>


class LfuCache {
public:
    /**
     * @brief Создает новый LFU кэш с заданной емкостью.
     * 
     * @param capacity Максимальное количество элементов, которое может хранить кэш.
     */
    explicit LfuCache(size_t capacity);
    
    /**
     * @brief Полностью освобождает память, занятую кэшем.
     */
    ~LfuCache() = default;
    
    // Запрещаем копирование
    LfuCache(const LfuCache&) = delete;
    LfuCache& operator=(const LfuCache&) = delete;
    
    // Разрешаем перемещение
    LfuCache(LfuCache&&) = default;
    LfuCache& operator=(LfuCache&&) = default;
    
    /**
     * @brief Добавляет пару ключ-значение в кэш или обновляет значение существующего ключа.
     * 
     * Если ключ уже существует: обновляет значение и увеличивает частоту использования.
     * Если ключ новый:
     * 1. Если кэш полон, удаляет элемент с минимальной частотой (Least Frequently Used).
     *    При равенстве частот удаляется самый старый элемент (Least Recently Used).
     * 2. Вставляет новый элемент с частотой 1.
     * 
     * @param key Ключ (целое число).
     * @param value Значение (целое число).
     */
    void put(int32_t key, int32_t value);
    
    /**
     * @brief Получает значение по ключу и увеличивает частоту его использования.
     * 
     * @param key Искомый ключ.
     * @return int32_t Значение, связанное с ключом, или -1, если ключ не найден.
     */
    int32_t get(int32_t key);

private:
    struct Node {
        int32_t key;
        int32_t value;
        int32_t freq;
        
        Node* prev = nullptr;
        Node* next = nullptr;
        
        explicit Node(int32_t k, int32_t v) 
            : key(k), value(v), freq(1) {}
    };
    
    struct FreqList {
        Node* head = nullptr;
        Node* tail = nullptr;
        int32_t freq_key;
        
        explicit FreqList(int32_t freq) : freq_key(freq) {}
    };
    
    void updateNodeFreq(Node* node);
    void unlinkNodeFromFreqList(FreqList* list, Node* node);
    void attachNodeToFreqList(FreqList* list, Node* node);
    FreqList* getOrCreateFreqList(int32_t freq);
    void deleteEmptyFreqList(int32_t freq);
    
    size_t capacity_;
    size_t size_ = 0;
    int32_t min_freq_ = 0;
    
    // Используем unordered_map для хэш-таблиц
    std::unordered_map<int32_t, Node*> key_table_;
    std::unordered_map<int32_t, std::unique_ptr<FreqList>> freq_table_;
};

int LFUCacheTests();

#endif // LFU_H
