#include <bits/stdc++.h>
using namespace std;

/* Query: sum of depth^k over the path u..v, modulo 998244353.
   Root the tree at 1, let f_k[x] = sum of depth^k over root..x.  Then
   ans = f_k[u] + f_k[v] - f_k[lca] - f_k[parent(lca)].
   Queries are grouped by k, so only one f array is needed at a time. */

static const int MAXN = 300005, LOG = 19, MOD = 998244353;
int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ecnt;
int up[LOG][MAXN], dep[MAXN];
vector<int> ord;   /* BFS order */

void addEdge(int u, int v) { to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++; }

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    memset(head, -1, sizeof(head));
    for (int i = 1; i < n; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        addEdge(u, v); addEdge(v, u);
    }
    ord.reserve(n);
    ord.push_back(1);
    up[0][1] = 0;
    dep[1] = 0;
    vector<char> vis(n + 1, 0);
    vis[1] = 1;
    for (size_t i = 0; i < ord.size(); ++i) {
        int u = ord[i];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (vis[v]) continue;
            vis[v] = 1;
            dep[v] = dep[u] + 1;
            up[0][v] = u;
            for (int j = 1; j < LOG; ++j) up[j][v] = up[j - 1][up[j - 1][v]];
            ord.push_back(v);
        }
    }

    int m;
    if (scanf("%d", &m) != 1) return 0;
    vector<int> qu(m), qv(m), qk(m);
    vector<vector<int> > byk(51);
    for (int i = 0; i < m; ++i) {
        scanf("%d %d %d", &qu[i], &qv[i], &qk[i]);
        if (qk[i] < 1) qk[i] = 1;
        if (qk[i] > 50) qk[i] = 50;
        byk[qk[i]].push_back(i);
    }
    vector<int> ans(m, 0);
    vector<int> f(n + 1, 0);
    for (int k = 1; k <= 50; ++k) {
        if (byk[k].empty()) continue;
        f[1] = 0;
        for (size_t i = 1; i < ord.size(); ++i) {
            int u = ord[i];
            long long cur = 1;
            for (int t = 0; t < k; ++t) cur = cur * dep[u] % MOD;
            f[u] = (int)((f[up[0][u]] + cur) % MOD);
        }
        for (size_t t = 0; t < byk[k].size(); ++t) {
            int idx = byk[k][t], u = qu[idx], v = qv[idx];
            int a = u, b = v;
            if (dep[a] < dep[b]) swap(a, b);
            int diff = dep[a] - dep[b];
            for (int j = 0; j < LOG; ++j)
                if (diff >> j & 1) a = up[j][a];
            if (a != b) {
                for (int j = LOG - 1; j >= 0; --j)
                    if (up[j][a] != up[j][b]) { a = up[j][a]; b = up[j][b]; }
                a = up[0][a];
            }
            int l = a;
            long long res = (long long)f[u] + f[v] - f[l] - f[up[0][l]];
            res %= MOD;
            if (res < 0) res += MOD;
            ans[idx] = (int)res;
        }
    }
    for (int i = 0; i < m; ++i) printf("%d\n", ans[i]);
    return 0;
}
