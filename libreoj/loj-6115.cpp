#include <bits/stdc++.h>
using namespace std;

const int MAXN = 900005;
const int LOG = 20;

int n, m;
int par[MAXN], dep[MAXN];
int up[LOG][MAXN];

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int diff = dep[u] - dep[v];
    for (int i = 0; i < LOG; i++) {
        if ((diff >> i) & 1) u = up[i][u];
    }
    if (u == v) return u;
    for (int i = LOG - 1; i >= 0; i--) {
        if (up[i][u] != up[i][v]) {
            u = up[i][u];
            v = up[i][v];
        }
    }
    return up[0][u];
}

int main() {
    scanf("%d %d", &n, &m);
    par[1] = 1;
    dep[1] = 0;
    for (int i = 2; i <= n; i++) {
        scanf("%d", &par[i]);
        dep[i] = dep[par[i]] + 1;
    }
    for (int i = 1; i <= n; i++) up[0][i] = par[i];
    for (int k = 1; k < LOG; k++) {
        for (int i = 1; i <= n; i++) {
            up[k][i] = up[k - 1][up[k - 1][i]];
        }
    }
    while (m--) {
        int u, v;
        scanf("%d %d", &u, &v);
        printf("%d\n", lca(u, v));
    }
    return 0;
}
// Time: O((n + m) log n), Memory: O(n log n)
