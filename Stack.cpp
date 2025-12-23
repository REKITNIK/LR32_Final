#include "Stack.h"

void initializeStack(Stack* stack) {
    stack->head = nullptr;
    stack->size = 0;
}

void pushStack(Stack* stack, const string& data) {
    if (stack->size >= Stack::MAX_SIZE) {
        throw overflow_error("Переполнение стека");
    }
    
    SNode* newNode = new SNode{data, stack->head};
    stack->head = newNode;
    stack->size++;
}

string popStack(Stack* stack) {
    if (!stack->head) {
        throw underflow_error("Стек пустой");
    }
    
    SNode* oldHead = stack->head;
    string data = oldHead->key;
    stack->head = oldHead->next;
    delete oldHead;
    stack->size--;
    
    return data;
}

string peekStack(const Stack* stack) {
    if (!stack->head) {
        throw underflow_error("Стек пустой");
    }
    return stack->head->key;
}

bool isStackEmpty(const Stack* stack) {
    return !stack->head;
}

bool isStackFull(const Stack* stack) {
    return stack->size >= Stack::MAX_SIZE;
}

size_t getStackSize(const Stack* stack) {
    return stack->size;
}

void clearStack(Stack* stack) {
    while (stack->head) {
        popStack(stack);
    }
}
