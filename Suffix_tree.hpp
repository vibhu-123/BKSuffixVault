#ifndef SUFFIX_TREE_H
#define SUFFIX_TREE_H

#include <iostream> // for cout, optional
#define MAX 256

struct SNode
{
    SNode* suffixLink;
    SNode* children[MAX];
    int suffixIndex;
    int* end;
    int start;
};

// Function prototypes
SNode* newNode(int start, int* end);
int edgeLength(SNode* a);
bool walkDown(SNode* A);
void extendSuffixTree(int pos);
void print(int i, int j);
void buildSuffixTree(char* text);
void setSuffixIndex(SNode* n, int labelHeight);
void freeSuffixTreeByPostOrder(SNode* n);
SNode* returnRoot();

#endif // SUFFIX_TREE_H
