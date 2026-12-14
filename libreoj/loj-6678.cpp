#include <bits/stdc++.h>
using namespace std;

const int MAXN = 250005;
const int LOG = 19;

struct Bund {
    long long mn, mx, up, down;
};

Bund mergeB(const Bund &A, const Bund &B) {
    Bund C;
    C.mn = min(A.mn, B.mn);
    C.mx = max(A.mx, B.mx);
    C.up = max(A.up, B.up);
    C.up = max(C.up, B.mx - A.mn);
    C.down = max(A.down, B.down);
    C.down = max(C.down, A.mx - B.mn);
    return C;
}

int n, m;
vector<int> g[MAXN];
long long pr[MAXN];
int dep[MAXN];
int par[LOG][MAXN];
Bund bun[LOG][MAXN];

void dfs(int u, int p) {
    par[0][u] = p;
    if (p == 0) bun[0][u] = Bund{pr[u], pr[u], 0, 0};
    else bun[0][u] = mergeB(Bund{pr[u], pr[u], 0, 0}, Bund{pr[p], pr[p], 0, 0});
    for (int v : g[u]) {
        if (v == p) continue;
        dep[v] = dep[u] + 1;
        dfs(v, u);
    }
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int diff = dep[u] - dep[v];
    for (int j = 0; j < LOG; j++) if (diff >> j & 1) u = par[j][u];
    if (u == v) return u;
    for (int j = LOG - 1; j >= 0; j--) {
        if (par[j][u] != par[j][v]) {
            u = par[j][u];
            v = par[j][v];
        }
    }
    return par[0][u];
}

Bund liftTo(int u, int target) {
    Bund res{0, 0, 0, 0};
    bool started = false;
    int diff = dep[u] - dep[target];
    for (int j = 0; j < LOG; j++) {
        if (diff >> j & 1) {
            if (!started) { res = bun[j][u]; started = true; }
            else res = mergeB(res, bun[j][u]);
            u = par[j][u];
        }
    }
    return res;
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%lld", &pr[i]);
    for (int i = 1; i < n; i++) {
        int x, y; scanf("%d %d", &x, &y);
        g[x].push_back(y);
        g[y].push_back(x);
    }
    dfs(1, 0);
    for (int j = 1; j < LOG; j++) {
        for (int u = 1; u <= n; u++) {
            int mid = par[j - 1][u];
            par[j][u] = par[j - 1][mid];
            if (mid == 0) bun[j][u] = bun[j - 1][u];
            else bun[j][u] = mergeB(bun[j - 1][u], bun[j - 1][mid]);
        }
    }
    scanf("%d", &m);
    while (m--) {
        int x, y; scanf("%d %d", &x, &y);
        int l = lca(x, y);
        Bund bx = liftTo(x, l);
        Bund by = liftTo(y, l);
        swap(by.up, by.down);
        Bund all = mergeB(bx, by);
        printf("%lld\n", max(0LL, all.up));
    }
    return 0;
}
// Time: O((n+m) log n), Memory: O(n log n)
