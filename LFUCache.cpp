
#include "LFUCache.h"
#include "LFUCacheTests.h"
#include <unordered_map>
#include <memory>
#include <algorithm>

LfuCache::LfuCache(size_t capacity) 
    : capacity_(capacity) {
    if (capacity == 0) {
        capacity_ = 0;
    }
}

void LfuCache::put(int32_t key, int32_t value) {
    if (capacity_ == 0) return;
    
    // 1. Поиск существующего ключа
    auto key_it = key_table_.find(key);
    if (key_it != key_table_.end()) {
        Node* node = key_it->second;
        node->value = value;
        updateNodeFreq(node);
        return;
    }
    
    // 2. Вставка нового элемента: проверка переполнения
    if (size_ >= capacity_) {
        auto min_freq_it = freq_table_.find(min_freq_);
        if (min_freq_it != freq_table_.end()) {
            FreqList* min_list = min_freq_it->second.get();
            if (min_list && min_list->tail) {
                Node* to_remove = min_list->tail;
                
                unlinkNodeFromFreqList(min_list, to_remove);
                key_table_.erase(to_remove->key);
                delete to_remove;
                size_--;
                
                // Удаляем список, если опустел
                if (!min_list->head) {
                    freq_table_.erase(min_freq_);
                }
            }
        }
    }
    
    // 3. Создание и добавление нового узла
    Node* new_node = new Node(key, value);
    if (!new_node) return;
    
    key_table_[key] = new_node;
    min_freq_ = 1;
    
    FreqList* list_one = getOrCreateFreqList(1);
    if (!list_one) {
        key_table_.erase(key);
        delete new_node;
        return;
    }
    
    attachNodeToFreqList(list_one, new_node);
    size_++;
}

int32_t LfuCache::get(int32_t key) {
    if (capacity_ == 0) return -1;
    
    auto key_it = key_table_.find(key);
    if (key_it == key_table_.end()) {
        return -1;
    }
    
    Node* node = key_it->second;
    updateNodeFreq(node);
    return node->value;
}

// --- Вспомогательные методы ---

LfuCache::FreqList* LfuCache::getOrCreateFreqList(int32_t freq) {
    auto it = freq_table_.find(freq);
    if (it != freq_table_.end()) {
        return it->second.get();
    }
    
    auto new_list = std::make_unique<FreqList>(freq);
    FreqList* raw_ptr = new_list.get();
    freq_table_[freq] = std::move(new_list);
    return raw_ptr;
}

void LfuCache::deleteEmptyFreqList(int32_t freq) {
    auto it = freq_table_.find(freq);
    if (it != freq_table_.end() && !it->second->head) {
        freq_table_.erase(it);
    }
}

void LfuCache::unlinkNodeFromFreqList(FreqList* list, Node* node) {
    if (node->prev) {
        node->prev->next = node->next;
    } else {
        list->head = node->next;
    }
    
    if (node->next) {
        node->next->prev = node->prev;
    } else {
        list->tail = node->prev;
    }
    
    node->prev = nullptr;
    node->next = nullptr;
}

void LfuCache::attachNodeToFreqList(FreqList* list, Node* node) {
    node->next = list->head;
    node->prev = nullptr;
    
    if (list->head) {
        list->head->prev = node;
    }
    list->head = node;
    
    if (!list->tail) {
        list->tail = node;
    }
}

void LfuCache::updateNodeFreq(Node* node) {
    int32_t old_freq = node->freq;
    FreqList* old_list = getOrCreateFreqList(old_freq);
    
    if (!old_list) return;

    unlinkNodeFromFreqList(old_list, node);
    
    // Если старый список опустел, чистим его
    if (!old_list->head) {
        if (min_freq_ == old_freq) {
            min_freq_++;
        }
        deleteEmptyFreqList(old_freq);
    }
    
    node->freq++;
    
    FreqList* new_list = getOrCreateFreqList(node->freq);
    if (!new_list) {
        // Аварийная ситуация: не удалось выделить память под новый список.
        key_table_.erase(node->key);
        delete node;
        size_--;
        return;
    }
    
    attachNodeToFreqList(new_list, node);
}


