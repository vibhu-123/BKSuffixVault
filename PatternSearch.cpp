#include "Suffix_tree.hpp"
#include "PatternSearch.hpp"
#include <iostream>

int* test2;  // Pointer to store results
int ind = 0;  // Index for tracking results

// Traverse an edge and compare it with a string
int traverseEdge(char* str, int idx, int start, int end, char* text) {
    int k = 0;
    for (k = start; k <= end && str[idx] != '\0'; k++, idx++) {
        if (text[k] != str[idx])
            return -1;  // Mismatch
    }
    if (str[idx] == '\0')
        return 1;  // Exact match
    return 0;  // Partial match
}

// Recursive traversal to count leaf nodes
int doTraversalToCountLeaf(SNode* n) {
    if (n == nullptr) return 0;
    if (n->suffixIndex > -1) {
        test2[ind++] = n->suffixIndex;  // Store suffix index
        return 1;
    }
    int count = 0;
    for (int i = 0; i < MAX; i++) {
        if (n->children[i] != nullptr)
            count += doTraversalToCountLeaf(n->children[i]);
    }
    return count;
}

// Count number of leaf nodes
int countLeaf(SNode* n) {
    if (n == nullptr) return 0;
    return doTraversalToCountLeaf(n);
}

// Recursive traversal to search for a string
int doTraversal(SNode* n, char* str, int idx, char* text) {
    if (n == nullptr) return -1;

    int res = -1;

    if (n->start != -1) {
        res = traverseEdge(str, idx, n->start, *(n->end), text);
        if (res == -1) return -1;

        if (res == 1) {
            if (n->suffixIndex > -1) {
                std::cout << "\nOrder count: 1\n";
                test2[ind++] = n->suffixIndex;
            } else {
                std::cout << "\nOrder count: " << countLeaf(n) << "\n";
            }
            return 1;
        }
    }

    idx += edgeLength(n);
    if (n->children[str[idx]] != nullptr)
        return doTraversal(n->children[str[idx]], str, idx, text);
    else
        return -1;
}

// Check for substring and store results
void checkForSubString(char* str, SNode* root, char* text, int* pos) {
    test2 = pos;
    int res = doTraversal(root, str, 0, text);
    test2[ind] = -1;  // Mark end
    if (res == 1) {
        ind = 0;  // Reset index
    } else {
        std::cout << "\n" << str << " is NOT ordered yet\n";
    }
}
