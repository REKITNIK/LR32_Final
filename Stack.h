#pragma once

#include <string>
#include <cstddef>
#include <stdexcept>

using namespace std;

struct SNode {
    string key;
    SNode* next = nullptr;
};

struct Stack {
    SNode* head = nullptr;
    size_t size = 0;
    static const size_t MAX_SIZE = 1000;
};

void initializeStack(Stack* stack);
void pushStack(Stack* stack, const string& data);
string popStack(Stack* stack);
string peekStack(const Stack* stack);
bool isStackEmpty(const Stack* stack);
bool isStackFull(const Stack* stack);
size_t getStackSize(const Stack* stack);
void clearStack(Stack* stack);

