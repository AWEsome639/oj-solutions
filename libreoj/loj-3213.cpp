#include <bits/stdc++.h>
using namespace std;

const int MAXN = 300005;
const int LOG = 19;

int head[MAXN], to[2 * MAXN], nxt[2 * MAXN], ecnt;
int n;
int sz[MAXN], sz2[MAXN];
int fa[MAXN], son[MAXN], son2[MAXN];
int faTmp[MAXN], sonTmp[MAXN];
int p[MAXN][LOG];
long long ans;

void addEdge(int u, int v) {
    to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

void dfs1(int u) {
    sz[u] = 1;
    son[u] = son2[u] = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa[u]) continue;
        fa[v] = u;
        dfs1(v);
        sz[u] += sz[v];
        if (sz[v] > sz[son[u]]) {
            son2[u] = son[u];
            son[u] = v;
        } else if (sz[v] > sz[son2[u]]) {
            son2[u] = v;
        }
    }
    p[u][0] = son[u];
    for (int j = 1; j < LOG; j++) p[u][j] = p[p[u][j - 1]][j - 1];
}

long long check(int u, int sum) {
    if (u == 0) return 0;
    int mx = max(sz2[sonTmp[u]], sum - sz2[u]);
    return (mx <= sum / 2) ? (long long)u : 0;
}

void dfs2(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa[u]) continue;

        sz2[u] = n - sz[v];
        sonTmp[u] = (son[u] == v) ? son2[u] : son[u];
        if (sz2[fa[u]] > sz2[sonTmp[u]]) sonTmp[u] = fa[u];
        p[u][0] = sonTmp[u];
        for (int j = 1; j < LOG; j++) p[u][j] = p[p[u][j - 1]][j - 1];
        faTmp[u] = 0;
        faTmp[v] = 0;

        int point = u;
        for (int j = LOG - 1; j >= 0; j--) {
            int q = p[point][j];
            if (q && sz2[u] - sz2[q] <= sz2[u] / 2) point = q;
        }
        ans += check(point, sz2[u]) + check(faTmp[point], sz2[u]) + check(sonTmp[point], sz2[u]);

        point = v;
        for (int j = LOG - 1; j >= 0; j--) {
            int q = p[point][j];
            if (q && sz2[v] - sz2[q] <= sz2[v] / 2) point = q;
        }
        ans += check(point, sz2[v]) + check(faTmp[point], sz2[v]) + check(sonTmp[point], sz2[v]);

        faTmp[u] = v;
        dfs2(v);
    }
    sz2[u] = sz[u];
    sonTmp[u] = son[u];
    faTmp[u] = fa[u];
    p[u][0] = son[u];
    for (int j = 1; j < LOG; j++) p[u][j] = p[p[u][j - 1]][j - 1];
}

int readInt() {
    int x = 0, f = 1;
    char c = getchar();
    while (c < '0' || c > '9') { if (c == '-') f = -1; c = getchar(); }
    while (c >= '0' && c <= '9') { x = x * 10 + c - '0'; c = getchar(); }
    return x * f;
}

int main() {
    int T = readInt();
    while (T--) {
        n = readInt();
        ecnt = 1;
        for (int i = 0; i <= n; i++) head[i] = 0;
        for (int i = 1; i < n; i++) {
            int u = readInt(), v = readInt();
            addEdge(u, v);
            addEdge(v, u);
        }
        ans = 0;
        dfs1(1);
        for (int i = 1; i <= n; i++) {
            sz2[i] = sz[i];
            faTmp[i] = fa[i];
            sonTmp[i] = son[i];
        }
        dfs2(1);
        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O(n log n), Memory: O(n log n)
