#ifndef FBT_H
#define FBT_H

#include <iostream>
#include <string>

struct BNode {
    int key = -1;
    BNode* left = nullptr;
    BNode* right = nullptr;
    BNode* parent = nullptr;
};

struct BTree {
    BNode* root = nullptr;
};

BNode* findPlaceNode(BNode* currentNode, int key);

void addNode(BTree* tree, int key);

BNode* findNode(const BTree& tree, int key);

BNode* findMinNode(BNode* currentNode);

void deleteNode(BTree* tree, int key);

int countInnerNodes(BNode* currentNode);

int countLeavesNodes(BNode* currentNode);

bool isFullTree(const BTree& tree);

int tGet(BTree* tree, int key);

#endif