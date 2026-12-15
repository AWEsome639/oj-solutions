#include <bits/stdc++.h>
using namespace std;

struct Node {
    int nxt[26];
    bool terminal;

    Node() : terminal(false) {
        for (int i = 0; i < 26; ++i) nxt[i] = -1;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<string> words(n);
    vector<Node> trie;
    trie.reserve(300005);
    trie.push_back(Node());

    for (int i = 0; i < n; ++i) {
        cin >> words[i];

        int p = 0;
        for (char ch : words[i]) {
            int c = ch - 'a';
            if (trie[p].nxt[c] == -1) {
                trie[p].nxt[c] = (int)trie.size();
                trie.push_back(Node());
            }
            p = trie[p].nxt[c];
        }
        trie[p].terminal = true;
    }

    vector<string> answer;

    for (const string &s : words) {
        int adj[26];
        memset(adj, 0, sizeof(adj));

        bool possible = true;
        int p = 0;

        for (int i = 0; i < (int)s.size(); ++i) {
            // Some other string is a proper prefix of s.
            if (trie[p].terminal) {
                possible = false;
                break;
            }

            int c = s[i] - 'a';

            // To make s smaller than every string that diverges here,
            // c must appear before every other child character.
            for (int d = 0; d < 26; ++d) {
                if (d != c && trie[p].nxt[d] != -1) {
                    adj[c] |= (1 << d);
                }
            }

            p = trie[p].nxt[c];
        }

        if (!possible) continue;

        int indeg[26];
        memset(indeg, 0, sizeof(indeg));

        for (int i = 0; i < 26; ++i) {
            for (int j = 0; j < 26; ++j) {
                if (i != j && (adj[i] & (1 << j))) {
                    ++indeg[j];
                }
            }
        }

        queue<int> q;
        for (int i = 0; i < 26; ++i) {
            if (indeg[i] == 0) q.push(i);
        }

        int visited = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            ++visited;

            for (int v = 0; v < 26; ++v) {
                if (u != v && (adj[u] & (1 << v))) {
                    --indeg[v];
                    if (indeg[v] == 0) q.push(v);
                }
            }
        }

        if (visited == 26) {
            answer.push_back(s);
        }
    }

    cout << answer.size() << '\n';
    for (const string &s : answer) {
        cout << s << '\n';
    }

    return 0;
}
