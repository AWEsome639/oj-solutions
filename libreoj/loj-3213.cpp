#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 300005;
static const int LOG = 20;

int head[MAXN], to[2 * MAXN], nxt[2 * MAXN], ecnt;
int n;
int sz[MAXN], son[MAXN], son2[MAXN], fa[MAXN];
int up[LOG][MAXN], down_[LOG][MAXN];
int order_[MAXN];

static inline void addEdge(int u, int v) {
    to[++ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt;
}

static int readInt() {
    int x = 0; char c = getchar();
    while (c < '0' || c > '9') { if (c == EOF) return 0; c = getchar(); }
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x;
}

// deepest node on heavy chain starting at u whose subtree size s satisfies 2*sz > lim
static inline int heavyWalk(int u, int lim) {
    int cur = u;
    for (int j = LOG - 1; j >= 0; j--) {
        int q = down_[j][cur];
        if (q && 2 * sz[q] > lim) cur = q;
    }
    return cur;
}

int main() {
    FILE *fin = fopen("centroid.in", "r");
    if (fin) {
        fclose(fin);
        freopen("centroid.in", "r", stdin);
        freopen("centroid.out", "w", stdout);
    }
    int T = readInt();
    while (T--) {
        n = readInt();
        ecnt = 0;
        for (int i = 0; i <= n; i++) head[i] = 0;
        for (int i = 1; i < n; i++) {
            int u = readInt(), v = readInt();
            addEdge(u, v);
            addEdge(v, u);
        }
        // iterative DFS order
        int cnt = 0;
        order_[cnt++] = 1;
        fa[1] = 0;
        for (int idx = 0; idx < cnt; idx++) {
            int u = order_[idx];
            for (int e = head[u]; e; e = nxt[e]) {
                int v = to[e];
                if (v == fa[u]) continue;
                fa[v] = u;
                order_[cnt++] = v;
            }
        }
        // bottom-up sizes and top-two heavy children
        for (int idx = n - 1; idx >= 0; idx--) {
            int u = order_[idx];
            sz[u] = 1;
            son[u] = 0;
            son2[u] = 0;
            for (int e = head[u]; e; e = nxt[e]) {
                int v = to[e];
                if (v == fa[u]) continue;
                sz[u] += sz[v];
                if (sz[v] > sz[son[u]]) {
                    son2[u] = son[u];
                    son[u] = v;
                } else if (sz[v] > sz[son2[u]]) {
                    son2[u] = v;
                }
            }
        }
        for (int u = 1; u <= n; u++) {
            up[0][u] = fa[u];
            down_[0][u] = son[u];
        }
        for (int j = 1; j < LOG; j++) {
            for (int u = 1; u <= n; u++) {
                up[j][u] = up[j - 1][up[j - 1][u]];
                down_[j][u] = down_[j - 1][down_[j - 1][u]];
            }
        }
        long long ans = 0;
        for (int v = 2; v <= n; v++) {
            int s = sz[v];
            // component T_v (subtree of v), size s
            int c = heavyWalk(v, s);
            ans += c;
            int h = son[c];
            if (h && 2 * sz[h] == s) ans += h;
            // component V \ T_v, size m
            int m = n - s;
            int K = (n + s) / 2;
            int cur = v;
            for (int j = LOG - 1; j >= 0; j--) {
                int anc = up[j][cur];
                if (anc && sz[anc] <= K) cur = anc;
            }
            int x = up[0][cur]; // parent of highest ancestor with sz <= K
            // cur is the child of x on path to v
            int y = (son[x] == cur) ? son2[x] : son[x];
            if (y && 2 * sz[y] > m) {
                int z = heavyWalk(y, m);
                ans += z;
                int hz = son[z];
                if (hz && 2 * sz[hz] == m) ans += hz;
            } else {
                ans += x;
                if (2 * (sz[cur] - sz[v]) == m) ans += cur;
                else if (y && 2 * sz[y] == m) ans += y;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
