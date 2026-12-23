#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000000;
const int MAXBIT = 27; // Since z <= 1e8 < 2^27
const int TRIE_SIZE = 8200000;

struct TrieNode {
    int ch[2]; // Children nodes
    int cnt;   // Count of numbers passing through this node
};

TrieNode trie[TRIE_SIZE];
int nodeCount = 1; // Root node starts at index 1

void insert(int x) {
    int node = 1; // Start from root
    for (int i = MAXBIT - 1; i >= 0; --i) {
        int bit = (x >> i) & 1;
        if (!trie[node].ch[bit]) {
            trie[node].ch[bit] = ++nodeCount;
        }
        node = trie[node].ch[bit];
        trie[node].cnt++;
    }
}

int queryLess(int x, int k) {
    int node = 1, result = 0;
    for (int i = MAXBIT - 1; i >= 0; --i) {
        if (!node) break;
        int xb = (x >> i) & 1;
        int kb = (k >> i) & 1;
        if (kb == 1) {
            if (trie[node].ch[xb]) {
                result += trie[trie[node].ch[xb]].cnt;
            }
            node = trie[node].ch[xb ^ 1];
        } else {
            node = trie[node].ch[xb];
        }
    }
    return result;
}

int head[MAXN + 1], to[2 * MAXN], nxt[2 * MAXN], wt[2 * MAXN], edgeCount = 0;
int rootXor[MAXN + 1];

void addEdge(int u, int v, int w) {
    to[edgeCount] = v;
    wt[edgeCount] = w;
    nxt[edgeCount] = head[u];
    head[u] = edgeCount++;
}

void computeRootXor(int n) {
    queue<int> q;
    vector<bool> visited(n + 1, false);
    q.push(1);
    visited[1] = true;
    rootXor[1] = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int i = head[u]; i != -1; i = nxt[i]) {
            int v = to[i], w = wt[i];
            if (!visited[v]) {
                visited[v] = true;
                rootXor[v] = rootXor[u] ^ w;
                q.push(v);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    memset(head, -1, sizeof(head));

    for (int i = 0; i < n - 1; ++i) {
        int x, y, z;
        cin >> x >> y >> z;
        addEdge(x, y, z);
        addEdge(y, x, z);
    }

    computeRootXor(n);

    long long totalPairs = 1LL * n * (n - 1) / 2;
    long long lessPairs = 0;

    for (int i = 1; i <= n; ++i) {
        lessPairs += queryLess(rootXor[i], k);
        insert(rootXor[i]);
    }

    cout << totalPairs - lessPairs << '\n';
    return 0;
}
