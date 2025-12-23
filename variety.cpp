#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <numeric>
#include <climits>
#include "ForwardList.h"
#include "variety.h"

using namespace std;

// Функция для преобразования строки в число с проверкой
int stringToInt(const string& str) {
    try {
        size_t pos;
        int value = stoi(str, &pos);
        if (pos != str.length()) {
            throw invalid_argument("Некорректные символы в числе");
        }
        return value;
    } catch (const exception& e) {
        throw invalid_argument("Не удалось преобразовать '" + str + "' в число");
    }
}

// Функция для вычисления суммы элементов списка
int calculateSum(const ForwardList* list) {
    int sum = 0;
    FNode* current = list->head;
    while (current) {
        sum += stringToInt(current->key);
        current = current->next;
    }
    return sum;
}

// Функция для преобразования списка в вектор
vector<int> listToVector(const ForwardList* list) {
    vector<int> result;
    FNode* current = list->head;
    while (current) {
        result.push_back(stringToInt(current->key));
        current = current->next;
    }
    return result;
}

// Функция для создания списка из вектора
ForwardList* vectorToList(const vector<int>& vec) {
    ForwardList* list = createFL();
    for (int num : vec) {
        pushBackFL(list, to_string(num));
    }
    return list;
}

// Рекурсивный поиск оптимального разбиения
void findOptimalPartition(const vector<int>& numbers, int index, int sum1, int sum2,
                         vector<bool>& currentAssignment, vector<bool>& bestAssignment,
                         int& minDiff, int totalSum) {
    if (index == numbers.size()) {
        int diff = abs(sum1 - sum2);
        if (diff < minDiff) {
            minDiff = diff;
            bestAssignment = currentAssignment;
        }
        return;
    }
    
    // Пробуем добавить текущий элемент в первое подмножество
    currentAssignment[index] = true;
    findOptimalPartition(numbers, index + 1, sum1 + numbers[index], sum2,
                        currentAssignment, bestAssignment, minDiff, totalSum);
    
    // Пробуем добавить текущий элемент во второе подмножество
    currentAssignment[index] = false;
    findOptimalPartition(numbers, index + 1, sum1, sum2 + numbers[index],
                        currentAssignment, bestAssignment, minDiff, totalSum);
}

// Жадный алгоритм с улучшениями для больших чисел
void improvedGreedyPartition(const vector<int>& numbers, ForwardList* subset1, ForwardList* subset2) {
    if (numbers.empty()) return;
    
    vector<int> sorted = numbers;
    sort(sorted.rbegin(), sorted.rend());
    
    int sum1 = 0, sum2 = 0;
    vector<bool> assignment(numbers.size(), false);
    
    // Для очень больших множеств используем ограниченный перебор
    if (numbers.size() <= 20) {
        // Для маленьких множеств - полный перебор
        vector<bool> bestAssignment(numbers.size(), false);
        int minDiff = INT_MAX;
        int totalSum = accumulate(numbers.begin(), numbers.end(), 0);
        
        findOptimalPartition(numbers, 0, 0, 0, assignment, bestAssignment, minDiff, totalSum);
        
        // Создаем подмножества на основе лучшего назначения
        for (size_t i = 0; i < numbers.size(); i++) {
            if (bestAssignment[i]) {
                pushBackFL(subset1, to_string(numbers[i]));
            } else {
                pushBackFL(subset2, to_string(numbers[i]));
            }
        }
        return;
    }
    
    // Для больших множеств - улучшенный жадный алгоритм
    for (size_t i = 0; i < sorted.size(); i++) {
        if (sum1 <= sum2) {
            pushBackFL(subset1, to_string(sorted[i]));
            sum1 += sorted[i];
            assignment[i] = true;
        } else {
            pushBackFL(subset2, to_string(sorted[i]));
            sum2 += sorted[i];
            assignment[i] = false;
        }
    }
    
    // Локальные улучшения
    bool improved = true;
    int iterations = 0;
    int maxIterations = 100;
    
    while (improved && iterations < maxIterations) {
        improved = false;
        iterations++;
        
        int currentDiff = abs(sum1 - sum2);
        
        for (size_t i = 0; i < sorted.size() && !improved; i++) {
            for (size_t j = i + 1; j < sorted.size() && !improved; j++) {
                if (assignment[i] != assignment[j]) {
                    // Пробуем поменять элементы между подмножествами
                    int newSum1 = sum1;
                    int newSum2 = sum2;
                    
                    if (assignment[i]) {
                        // i в subset1, j в subset2 -> меняем местами
                        newSum1 = sum1 - sorted[i] + sorted[j];
                        newSum2 = sum2 - sorted[j] + sorted[i];
                    } else {
                        // i в subset2, j в subset1 -> меняем местами
                        newSum1 = sum1 - sorted[j] + sorted[i];
                        newSum2 = sum2 - sorted[i] + sorted[j];
                    }
                    
                    int newDiff = abs(newSum1 - newSum2);
                    
                    if (newDiff < currentDiff) {
                        // Принимаем обмен
                        if (assignment[i]) {
                            // Удаляем i из subset1, добавляем в subset2
                            // Удаляем j из subset2, добавляем в subset1
                            // Проще перестроить списки
                            deleteFL(subset1);
                            deleteFL(subset2);
                            subset1 = createFL();
                            subset2 = createFL();
                            
                            assignment[i] = !assignment[i];
                            assignment[j] = !assignment[j];
                            
                            for (size_t k = 0; k < sorted.size(); k++) {
                                if (assignment[k]) {
                                    pushBackFL(subset1, to_string(sorted[k]));
                                } else {
                                    pushBackFL(subset2, to_string(sorted[k]));
                                }
                            }
                            
                            sum1 = newSum1;
                            sum2 = newSum2;
                            improved = true;
                        }
                    }
                }
            }
        }
    }
}

// Основная функция разбиения
void partitionSet(const ForwardList* originalSet, ForwardList* subset1, ForwardList* subset2) {
    vector<int> numbers = listToVector(originalSet);
    
    if (numbers.size() <= 20) {
        // Для маленьких множеств используем полный перебор
        improvedGreedyPartition(numbers, subset1, subset2);
    } else {
        // Для больших множеств используем улучшенный жадный алгоритм
        improvedGreedyPartition(numbers, subset1, subset2);
    }
}

int variety() {
    cout << "Введите натуральные числа через пробел (пустая строка для завершения): " << endl;
    string input;
    ForwardList* originalSet = createFL();
    
    while (true) {
        getline(cin, input);
        
        if (input.empty()) {
            break;
        }
        
        stringstream ss(input);
        string token;
        bool hasValidNumbers = false;
        
        while (ss >> token) {
            try {
                int value = stringToInt(token);
                if (value > 0) {
                    pushBackFL(originalSet, token);  // Сохраняем как строку
                    hasValidNumbers = true;
                } else {
                    cout << "Ошибка: '" << token << "' не является натуральным числом (должно быть > 0)" << endl;
                }
            } catch (const exception& e) {
                cout << "Ошибка: " << e.what() << endl;
            }
        }
        
        if (!hasValidNumbers) {
            cout << "Введите натуральные числа через пробел или пустую строку для завершения" << endl;
        }
    };
    
    if (isEmptyFL(originalSet)) {
        cout << "Множество пустое!" << endl;
        deleteFL(originalSet);
        return 0;
    }
    
    if (getSizeFL(originalSet) == 1) {
        string singleValue = frontFL(originalSet);
        cout << "Только один элемент: {" << singleValue << "}" << endl;
        cout << "Второе подмножество пустое" << endl;
        cout << "Разница сумм: " << singleValue << endl;
        deleteFL(originalSet);
        return 0;
    }
    
    // Создаем подмножества
    ForwardList* subset1 = createFL();
    ForwardList* subset2 = createFL();
    
    // Выполняем разбиение
    partitionSet(originalSet, subset1, subset2);
    
    // Вычисляем результаты
    int sum1 = calculateSum(subset1);
    int sum2 = calculateSum(subset2);
    int difference = abs(sum1 - sum2);
    int totalSum = sum1 + sum2;
    
    // Выводим результаты
    cout << "\n=== РЕЗУЛЬТАТ РАЗБИЕНИЯ ===" << endl;
    cout << "Всего элементов: " << getSizeFL(originalSet) << endl;
    cout << "Общая сумма: " << totalSum << endl;
    cout << endl;
    
    cout << "Подмножество 1 (" << sum1 << "): {";
    FNode* node = subset1->head;
    while (node) {
        cout << node->key;
        if (node->next) cout << ", ";
        node = node->next;
    }
    cout << "}" << endl;
    
    cout << "Подмножество 2 (" << sum2 << "): {";
    node = subset2->head;
    while (node) {
        cout << node->key;
        if (node->next) cout << ", ";
        node = node->next;
    }
    cout << "}" << endl;
    
    cout << "\nРазница сумм: " << difference << endl;
    cout << "Относительная ошибка: " << fixed << (double)difference / totalSum * 100 << "%" << endl;
    
    // Проверяем корректность
    vector<int> allNumbers;
    node = subset1->head;
    while (node) {
        allNumbers.push_back(stringToInt(node->key));
        node = node->next;
    }
    node = subset2->head;
    while (node) {
        allNumbers.push_back(stringToInt(node->key));
        node = node->next;
    }
    
    vector<int> originalNumbers = listToVector(originalSet);
    sort(allNumbers.begin(), allNumbers.end());
    sort(originalNumbers.begin(), originalNumbers.end());
    
    if (allNumbers == originalNumbers) {
        cout << "✓ Разбиение корректно (все элементы сохранены)" << endl;
    } else {
        cout << "✗ Ошибка: потеряны некоторые элементы!" << endl;
    }
    
    // Освобождаем память
    deleteFL(originalSet);
    deleteFL(subset1);
    deleteFL(subset2);
    
    return 0;
}

