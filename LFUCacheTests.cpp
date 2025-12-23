#include <iostream>
#include <cassert>
#include "LFUCache.h"

/**
 * @brief Базовый тест функциональности LFU (сценарий из задания).
 */
void test_basic_scenario() {
    LfuCache lfu(2);
    
    lfu.put(5, 7);
    lfu.put(4, 6);
    // Кэш: [5(1), 4(1)], min_freq=1
    
    lfu.put(3, 5); // Вытесняет 5 (LRU среди freq=1)
    lfu.put(2, 4); // Вытесняет 4
    lfu.put(1, 3); // Вытесняет 3
    
    int32_t r1 = lfu.get(1); // Возвращает 3, freq=2
    int32_t r2 = lfu.get(2); // Возвращает 4, freq=2
    int32_t r3 = lfu.get(3); // -1
    int32_t r4 = lfu.get(4); // -1
    int32_t r5 = lfu.get(5); // -1
    
    std::cout << "[TEST] Basic Scenario ... ";
    if (r1 == 3 && r2 == 4 && r3 == -1 && r4 == -1 && r5 == -1) {
        std::cout << "OK\n";
    } else {
        std::cout << "FAIL (Got: " << r1 << " " << r2 << " " << r3 
                  << " " << r4 << " " << r5 << ")\n";
        assert(0);
    }
}

/**
 * @brief Тест очистки списков частот (Memory Bloat Check).
 */
void test_freq_list_cleanup() {
    LfuCache lfu(1);
    
    // Поднимаем частоту элемента до 100
    lfu.put(1, 10);
    for (int i = 0; i < 100; i++) {
        lfu.get(1);
    }
    
    // Добавляем новый элемент, вытесняя старый (1) с частотой 101.
    lfu.put(2, 20);
    
    int32_t r1 = lfu.get(1);
    int32_t r2 = lfu.get(2);
    
    std::cout << "[TEST] Freq List Cleanup ... ";
    if (r1 == -1 && r2 == 20) {
        std::cout << "OK\n";
    } else {
        std::cout << "FAIL\n";
        assert(0);
    }
}

/**
 * @brief Тест безопасности при нулевой емкости.
 */
void test_zero_capacity() {
    LfuCache lfu(0);
    lfu.put(1, 1);
    int32_t res = lfu.get(1);
    
    std::cout << "[TEST] Zero Capacity ... ";
    if (res == -1) {
        std::cout << "OK\n";
    } else {
        std::cout << "FAIL\n";
        assert(0);
    }
}

/**
 * @brief Нагрузочный тест (Stress Test).
 */
void test_stress_inserts() {
    const int cap = 100;
    LfuCache lfu(cap);
    
    // Вставляем 1000 элементов
    for (int i = 0; i < 1000; i++) {
        lfu.put(i, i * 2);
    }
    
    // Должны остаться только последние 100 (900..999)
    int found = 0;
    for (int i = 900; i < 1000; i++) {
        if (lfu.get(i) != -1) found++;
    }
    
    int missing = 0;
    for (int i = 0; i < 900; i++) {
        if (lfu.get(i) != -1) missing++;
    }
    
    std::cout << "[TEST] Stress Inserts ... ";
    if (found == 100 && missing == 0) {
        std::cout << "OK\n";
    } else {
        std::cout << "FAIL (Found: " << found << ", Unexpected: " << missing << ")\n";
        assert(0);
    }
}

int LFUCacheTests() {
    test_basic_scenario();
    test_freq_list_cleanup();
    test_zero_capacity();
    test_stress_inserts();
    
    std::cout << "\nAll tests passed successfully.\n";
    return 0;
}
