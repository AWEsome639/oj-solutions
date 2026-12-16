#include <bits/stdc++.h>
using namespace std;

// Fast input
namespace FastIO {
    const int SZ = 1 << 16;
    char buf[SZ];
    int len = 0, pos = 0;
    inline int gc() {
        if (pos == len) {
            len = (int)fread(buf, 1, SZ, stdin);
            pos = 0;
            if (len <= 0) return -1;
        }
        return (unsigned char)buf[pos++];
    }
    inline int readInt() {
        int c = gc();
        while (c != -1 && c <= ' ') c = gc();
        if (c == -1) return 0;
        int x = 0;
        while (c > ' ') {
            x = x * 10 + (c - '0');
            c = gc();
        }
        return x;
    }
}

int main() {
    int n = FastIO::readInt();
    int m = FastIO::readInt();
    int X = FastIO::readInt();

    vector<int> eu(m), ev(m);
    vector<vector<int> > g(n + 1), rg(n + 1);
    for (int i = 0; i < m; i++) {
        int a = FastIO::readInt();
        int b = FastIO::readInt();
        eu[i] = a;
        ev[i] = b;
        g[a].push_back(b);
        rg[b].push_back(a);
    }

    // Iterative Kosaraju, first pass: finishing order on G
    vector<int> order;
    order.reserve(n);
    vector<char> vis(n + 1, 0);
    vector<int> it(n + 1, 0);
    vector<int> stk;
    stk.reserve(n);

    for (int s = 1; s <= n; s++) {
        if (vis[s]) continue;
        vis[s] = 1;
        it[s] = 0;
        stk.push_back(s);
        while (!stk.empty()) {
            int v = stk.back();
            if (it[v] < (int)g[v].size()) {
                int u = g[v][it[v]++];
                if (!vis[u]) {
                    vis[u] = 1;
                    it[u] = 0;
                    stk.push_back(u);
                }
            } else {
                order.push_back(v);
                stk.pop_back();
            }
        }
    }

    // Second pass on G^T, components get topological order ids
    vector<int> comp(n + 1, -1);
    vector<int> sz;
    int cc = 0;
    for (int i = n - 1; i >= 0; i--) {
        int s = order[i];
        if (comp[s] != -1) continue;
        comp[s] = cc;
        int total = 0;
        stk.clear();
        stk.push_back(s);
        while (!stk.empty()) {
            int v = stk.back();
            stk.pop_back();
            total++;
            for (size_t j = 0; j < rg[v].size(); j++) {
                int u = rg[v][j];
                if (comp[u] == -1) {
                    comp[u] = cc;
                    stk.push_back(u);
                }
            }
        }
        sz.push_back(total);
        cc++;
    }

    // Build condensation DAG, removing duplicated edges
    vector<vector<int> > dag(cc);
    for (int i = 0; i < m; i++) {
        int a = comp[eu[i]];
        int b = comp[ev[i]];
        if (a != b) dag[a].push_back(b);
    }
    for (int c = 0; c < cc; c++) {
        if (dag[c].empty()) continue;
        sort(dag[c].begin(), dag[c].end());
        dag[c].erase(unique(dag[c].begin(), dag[c].end()), dag[c].end());
    }

    // Longest weighted path and number of such paths
    vector<int> dp(cc), cnt(cc);
    for (int c = 0; c < cc; c++) {
        dp[c] = sz[c];
        cnt[c] = 1 % X;
    }
    for (int c = 0; c < cc; c++) {
        for (size_t j = 0; j < dag[c].size(); j++) {
            int v = dag[c][j];
            int cand = dp[c] + sz[v];
            if (cand > dp[v]) {
                dp[v] = cand;
                cnt[v] = cnt[c];
            } else if (cand == dp[v]) {
                cnt[v] = (int)(((long long)cnt[v] + cnt[c]) % X);
            }
        }
    }

    int K = 0;
    long long C = 0;
    for (int c = 0; c < cc; c++) {
        if (dp[c] > K) K = dp[c];
    }
    for (int c = 0; c < cc; c++) {
        if (dp[c] == K) C = (C + cnt[c]) % X;
    }

    printf("%d\n%lld\n", K, C % X);
    return 0;
}
