#include <bits/stdc++.h>
using namespace std;

struct BinaryTrie {
    vector<array<int, 2>> child;

    explicit BinaryTrie(int maxNodes) {
        child.reserve(maxNodes);
        child.push_back({0, 0});
    }

    void insertValue(long long x) {
        int p = 0;
        for (int b = 30; b >= 0; --b) {
            int c = (int)((x >> b) & 1LL);
            if (child[p][c] == 0) {
                child[p][c] = (int)child.size();
                child.push_back({0, 0});
            }
            p = child[p][c];
        }
    }

    long long maxXorWith(long long x) const {
        int p = 0;
        long long result = 0;
        for (int b = 30; b >= 0; --b) {
            int c = (int)((x >> b) & 1LL);
            int wanted = c ^ 1;
            if (child[p][wanted] != 0) {
                result |= (1LL << b);
                p = child[p][wanted];
            } else {
                p = child[p][c];
            }
        }
        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) {
        return 0;
    }

    vector<vector<pair<int, long long>>> graph(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        graph[u].push_back(make_pair(v, w));
        graph[v].push_back(make_pair(u, w));
    }

    vector<long long> rootXor(n + 1, 0);
    vector<int> parent(n + 1, 0);
    vector<int> stackNodes;
    stackNodes.reserve(n);
    stackNodes.push_back(1);
    parent[1] = -1;

    while (!stackNodes.empty()) {
        int u = stackNodes.back();
        stackNodes.pop_back();

        for (size_t i = 0; i < graph[u].size(); ++i) {
            int v = graph[u][i].first;
            long long w = graph[u][i].second;
            if (v == parent[u]) {
                continue;
            }
            parent[v] = u;
            rootXor[v] = rootXor[u] ^ w;
            stackNodes.push_back(v);
        }
    }

    BinaryTrie trie(n * 31 + 5);
    trie.insertValue(rootXor[1]);

    long long answer = 0;
    for (int v = 2; v <= n; ++v) {
        answer = max(answer, trie.maxXorWith(rootXor[v]));
        trie.insertValue(rootXor[v]);
    }

    cout << answer << '\n';
    return 0;
}
