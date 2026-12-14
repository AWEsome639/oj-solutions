#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 300005;
static const int LOG = 20;

int n;
int a[MAXN];
int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], ecnt;
int par[MAXN], dep[MAXN], orderArr[MAXN];
int up[LOG][MAXN];
int delta[MAXN];

void addEdge(int u, int v) {
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int d = dep[u] - dep[v];
    for (int j = 0; j < LOG; ++j) {
        if ((d >> j) & 1) u = up[j][u];
    }
    if (u == v) return u;
    for (int j = LOG - 1; j >= 0; --j) {
        if (up[j][u] != up[j][v]) {
            u = up[j][u];
            v = up[j][v];
        }
    }
    return up[0][u];
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);

    for (int i = 1; i < n; ++i) {
        int x, y;
        scanf("%d%d", &x, &y);
        addEdge(x, y);
        addEdge(y, x);
    }

    int qh = 0, qt = 0;
    orderArr[qt++] = 1;
    par[1] = 0;
    dep[1] = 0;

    while (qh < qt) {
        int u = orderArr[qh++];
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            up[0][v] = u;
            orderArr[qt++] = v;
        }
    }

    for (int j = 1; j < LOG; ++j) {
        for (int i = 1; i <= n; ++i) {
            up[j][i] = up[j - 1][up[j - 1][i]];
        }
    }

    for (int i = 1; i < n; ++i) {
        int u = a[i], v = a[i + 1];
        int w = lca(u, v);
        ++delta[u];
        ++delta[v];
        --delta[w];
        if (par[w]) --delta[par[w]];
    }

    for (int i = 2; i <= n; ++i) {
        int x = a[i];
        --delta[x];
        if (par[x]) ++delta[par[x]];
    }

    for (int i = n - 1; i > 0; --i) {
        int v = orderArr[i];
        delta[par[v]] += delta[v];
    }

    string out;
    out.reserve((size_t)n * 8);
    for (int i = 1; i <= n; ++i) {
        out += to_string(delta[i]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);

    return 0;
}
