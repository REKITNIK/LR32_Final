#include <iostream>
#include <vector>
#include <algorithm>
#include "FullBinaryTree.h"
#include "Forks.h"

using namespace std;

// Вспомогательная функция для рекурсивного обхода дерева
void collectNodesWithTwoChildren(BNode* node, vector<int>& result) {
    if (node == nullptr) {
        return;
    }
    
    // Проверяем, есть ли у вершины оба ребёнка
    if (node->left != nullptr && node->right != nullptr) {
        result.push_back(node->key);
    }
    
    // Рекурсивно обходим левое и правое поддеревья
    collectNodesWithTwoChildren(node->left, result);
    collectNodesWithTwoChildren(node->right, result);
}

// Основная функция для решения задачи
vector<int> findNodesWithTwoChildren(BTree* tree) {
    vector<int> result;
    
    if (tree == nullptr || tree->root == nullptr) {
        return result; // пустое дерево
    }
    
    collectNodesWithTwoChildren(tree->root, result);
    
    // Сортируем результат в порядке возрастания
    sort(result.begin(), result.end());
    
    return result;
}

int forks() {
    BTree tree;
    tree.root = nullptr;
    
    // Чтение последовательности чисел до 0
    int value;
    while (true) {
        cin >> value;
        if (value == 0) {
            break;
        }
        
        try {
            addNode(&tree, value);
        } catch (const runtime_error& e) {
            // Если ключ уже существует, просто игнорируем
            // По условию задачи этого не должно случиться
        }
    }
    
    // Находим вершины с двумя детьми
    vector<int> nodesWithTwoChildren = findNodesWithTwoChildren(&tree);
    
    // Выводим результат
    for (size_t i = 0; i < nodesWithTwoChildren.size(); i++) {
        cout << nodesWithTwoChildren[i];
        if (i != nodesWithTwoChildren.size() - 1) {
            cout << " ";
        }
    }
    cout << endl;
    
    // Очистка памяти (если нужно)
    // Для полной очистки нужно удалить все узлы дерева
    
    return 0;
}
