#ifndef FL_H
#define FL_H

#include <stdexcept>
#include <algorithm>
#include <cstddef>
#include <string>

struct FNode {
    std::string key;
    FNode* next = nullptr;
};

struct ForwardList {
    FNode* head = nullptr;
    FNode* tail = nullptr;
    std::size_t size = 0;
};

ForwardList* createFL();
void deleteFL(ForwardList* list);
void pushBackFL(ForwardList* list, const std::string& key);
void pushFrontFL(ForwardList* list, const std::string& key);
void insertBeforeFL(ForwardList* list, const std::string& key, int position);
void insertAfterFL(ForwardList* list, const std::string& key, int position);
void popFrontFL(ForwardList* list);
void popBackFL(ForwardList* list);
void removeAfterFL(ForwardList* list, FNode* prevNode);
bool removeByValueFL(ForwardList* list, const std::string& value);
FNode* findByValueFL(ForwardList* list, const std::string& value);
std::string frontFL(const ForwardList* list);
std::string backFL(const ForwardList* list);
std::string getAtFL(const ForwardList* list, std::size_t index);
bool isEmptyFL(const ForwardList* list);
std::size_t getSizeFL(const ForwardList* list);

#endif