#include <bits/stdc++.h>
using namespace std;

struct Node {
    int child[2];
    int pass;    // Number of messages whose path contains this node.
    int finish;  // Number of messages ending exactly at this node.

    Node() {
        child[0] = child[1] = -1;
        pass = 0;
        finish = 0;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M, N;
    if (!(cin >> M >> N)) return 0;

    vector<Node> trie;
    trie.reserve(500005);
    trie.push_back(Node());

    // Insert all intercepted messages into the trie.
    for (int i = 0; i < M; ++i) {
        int len;
        cin >> len;

        int cur = 0;
        trie[cur].pass++;

        for (int j = 0; j < len; ++j) {
            char c;
            cin >> c;
            int bit = c - '0';

            if (trie[cur].child[bit] == -1) {
                trie[cur].child[bit] = static_cast<int>(trie.size());
                trie.push_back(Node());
            }

            cur = trie[cur].child[bit];
            trie[cur].pass++;
        }

        trie[cur].finish++;
    }

    // Answer each query.
    for (int i = 0; i < N; ++i) {
        int len;
        cin >> len;

        int cur = 0;
        long long answer = 0;
        bool valid = true;

        for (int j = 0; j < len; ++j) {
            char c;
            cin >> c;
            int bit = c - '0';

            if (!valid) continue;

            int nxt = trie[cur].child[bit];
            if (nxt == -1) {
                // No message shares this prefix.
                valid = false;
            } else {
                cur = nxt;
                // Messages ending here are prefixes of the query.
                answer += trie[cur].finish;
            }
        }

        if (valid) {
            // Messages longer than the query that have it as a prefix.
            answer += trie[cur].pass - trie[cur].finish;
        }

        cout << answer << '\n';
    }

    return 0;
}
