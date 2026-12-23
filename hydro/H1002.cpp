#include <bits/stdc++.h>
using namespace std;

// Define the maximum number of bits needed for the binary representation of the numbers
const int MAX_BITS = 27;

struct TrieNode {
    int children[2]; // Pointers to the left (0) and right (1) children
    TrieNode() {
        children[0] = children[1] = 0;
    }
};

vector<TrieNode> trie; // Flat binary trie

// Insert a number into the trie
void insert(int num) {
    int node = 1; // Start at the root node
    for (int bit = MAX_BITS - 1; bit >= 0; --bit) {
        int currentBit = (num >> bit) & 1;
        if (trie[node].children[currentBit] == 0) {
            trie.push_back(TrieNode());
            trie[node].children[currentBit] = trie.size() - 1;
        }
        node = trie[node].children[currentBit];
    }
}

// Query the maximum XOR for a number against the numbers in the trie
int query(int num) {
    int node = 1; // Start at the root node
    int maxXor = 0;
    for (int bit = MAX_BITS - 1; bit >= 0; --bit) {
        int currentBit = (num >> bit) & 1;
        int oppositeBit = 1 - currentBit;
        if (trie[node].children[oppositeBit] != 0) {
            maxXor |= (1 << bit);
            node = trie[node].children[oppositeBit];
        } else {
            node = trie[node].children[currentBit];
        }
    }
    return maxXor;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }

    trie.reserve(8200000); // Reserve enough space for the trie
    trie.push_back(TrieNode()); // Dummy node at index 0
    trie.push_back(TrieNode()); // Root node at index 1

    insert(a[0]); // Insert the first number into the trie
    int maxResult = 0;

    for (int i = 1; i < n; ++i) {
        maxResult = max(maxResult, query(a[i]));
        insert(a[i]);
    }

    cout << maxResult << '\n';
    return 0;
}
