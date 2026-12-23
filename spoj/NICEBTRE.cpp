#include <bits/stdc++.h>
using namespace std;

// Function to parse the tree and calculate its depth
int parse(const string &tree, int &idx) {
    char c = tree[idx++];
    if (c == 'l') {
        return 0; // Leaf node has depth 0
    } else if (c == 'n') {
        int leftDepth = parse(tree, idx);  // Parse left subtree
        int rightDepth = parse(tree, idx); // Parse right subtree
        return 1 + max(leftDepth, rightDepth); // Depth of internal node
    }
    return 0; // This line should never be reached
}

int main() {
    int T;
    cin >> T; // Number of test cases
    while (T--) {
        string tree;
        cin >> tree; // Preorder traversal of the tree
        int idx = 0;
        cout << parse(tree, idx) << endl; // Calculate and output the depth
    }
    return 0;
}
