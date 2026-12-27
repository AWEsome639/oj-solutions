#include <bits/stdc++.h>
using namespace std;

// Trie node definition
struct TrieNode {
    TrieNode* next[26];
    bool is_word;
    TrieNode() : is_word(false) {
        memset(next, 0, sizeof(next));
    }
    ~TrieNode() {
        for (int i = 0; i < 26; ++i)
            if (next[i]) delete next[i];
    }
};

// Insert a word into the trie
void insert(TrieNode* root, const string& word) {
    TrieNode* node = root;
    for (char c : word) {
        int idx = c - 'a';
        if (!node->next[idx]) node->next[idx] = new TrieNode();
        node = node->next[idx];
    }
    node->is_word = true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<string> dict(n);
    int max_word_len = 0;
    for (int i = 0; i < n; ++i) {
        cin >> dict[i];
        max_word_len = max(max_word_len, (int)dict[i].size());
    }

    // Build trie
    TrieNode* root = new TrieNode();
    for (const string& word : dict) {
        insert(root, word);
    }

    string article;
    for (int t = 0; t < m; ++t) {
        cin >> article;
        int L = article.size();
        vector<bool> dp(L + 1, false);
        dp[0] = true;
        int max_pos = 0;
        for (int i = 0; i < L; ++i) {
            if (!dp[i]) continue;
            TrieNode* node = root;
            for (int j = i; j < L && j - i < max_word_len; ++j) {
                int idx = article[j] - 'a';
                if (!node->next[idx]) break;
                node = node->next[idx];
                if (node->is_word) {
                    dp[j + 1] = true;
                    if (j + 1 > max_pos) max_pos = j + 1;
                }
            }
        }
        cout << max_pos << '\n';
    }

    delete root;
    return 0;
}
