#include <bits/stdc++.h>
// XOR Path Maximum - WC2011
// Author: GPT-4
// C++14

using namespace std;
typedef unsigned long long ull;
const int MAXN = 50005;

struct Edge {
    int to;
    ull w;
};

vector<Edge> g[MAXN];
ull dist[MAXN];
bool vis[MAXN];

// 64-bit linear basis for XOR
struct LinearBasis {
    ull b[64];
    LinearBasis() { memset(b, 0, sizeof(b)); }
    void insert(ull x) {
        for (int i = 63; i >= 0; --i) {
            if (!(x & (1ULL << i))) continue;
            if (!b[i]) {
                b[i] = x;
                break;
            }
            x ^= b[i];
        }
    }
    ull maximize(ull x) {
        for (int i = 63; i >= 0; --i) {
            if ((x ^ b[i]) > x) x ^= b[i];
        }
        return x;
    }
};

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 0; i < m; ++i) {
        int u, v;
        ull w;
        scanf("%d%d%llu", &u, &v, &w);
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }

    // BFS to compute dist[] (xor from 1 to each node)
    queue<int> q;
    dist[1] = 0;
    vis[1] = true;
    q.push(1);

    LinearBasis lb;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (const auto& e : g[u]) {
            int v = e.to;
            ull w = e.w;
            if (!vis[v]) {
                dist[v] = dist[u] ^ w;
                vis[v] = true;
                q.push(v);
            } else {
                // Found a cycle: dist[u] ^ w ^ dist[v]
                ull cyc = dist[u] ^ w ^ dist[v];
                if (cyc) lb.insert(cyc);
            }
        }
    }

    ull ans = lb.maximize(dist[n]);
    printf("%llu\n", ans);
    return 0;
}
