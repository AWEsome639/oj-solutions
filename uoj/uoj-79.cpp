// UOJ #79 一般图最大匹配
// 做法: 带花树（Edmonds' Blossom，BFS 增广 + 缩花），O(n^3)
// 输入: n, m; 接下来 m 行 (v,u) 表示一条无向边, n <= 500, m <= 124750
// 输出: 第一行匹配数; 第二行 n 个整数, 第 v 个是 v 的配对编号, 无则 0
#include <cstdio>
#include <cstring>
#include <vector>

static const int MAXN = 505;
static const int MAXM = 130000;

static int n, m;
static int head[MAXN], nxt[2 * MAXM], to[2 * MAXM], ecnt = 0;

static inline void addEdge(int u, int v) {
    to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
    to[ecnt] = u; nxt[ecnt] = head[v]; head[v] = ecnt++;
}

static int match_[MAXN], p[MAXN], base[MAXN], q[MAXN];
static char used[MAXN], blossom[MAXN];

static int lca(int a, int b) {
    static char vis[MAXN];
    for (int i = 1; i <= n; ++i) vis[i] = 0;
    for (;;) {
        a = base[a];
        vis[a] = 1;
        if (match_[a] == -1) break;
        a = p[match_[a]];
    }
    for (;;) {
        b = base[b];
        if (vis[b]) return b;
        b = p[match_[b]];
    }
}

static void markPath(int v, int b, int child) {
    while (base[v] != b) {
        blossom[base[v]] = blossom[base[match_[v]]] = 1;
        p[v] = child;
        child = match_[v];
        v = p[match_[v]];
    }
}

// 从 root（未匹配点）出发找增广路；找到则增广并返回 true
static bool findPath(int root) {
    for (int i = 1; i <= n; ++i) { used[i] = 0; p[i] = -1; base[i] = i; }
    used[root] = 1;
    int qh = 0, qt = 0;
    q[qt++] = root;
    while (qh < qt) {
        int v = q[qh++];
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (base[v] == base[u] || match_[v] == u) continue;
            if (u == root || (match_[u] != -1 && p[match_[u]] != -1)) {
                // 发现奇环 => 缩花
                int curbase = lca(v, u);
                for (int i = 1; i <= n; ++i) blossom[i] = 0;
                markPath(v, curbase, u);
                markPath(u, curbase, v);
                for (int i = 1; i <= n; ++i)
                    if (blossom[base[i]]) {
                        base[i] = curbase;
                        if (!used[i]) { used[i] = 1; q[qt++] = i; }
                    }
            } else if (p[u] == -1) {
                p[u] = v;
                if (match_[u] == -1) {
                    // 增广
                    int cur = u;
                    while (cur != -1) {
                        int pv = p[cur];
                        int ppv = match_[pv];
                        match_[cur] = pv;
                        match_[pv] = cur;
                        cur = ppv;
                    }
                    return true;
                }
                used[match_[u]] = 1;
                q[qt++] = match_[u];
            }
        }
    }
    return false;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (n < 0) n = 0;
    if (m < 0) m = 0;
    for (int i = 1; i <= n; ++i) head[i] = -1;
    for (int i = 0; i < m; ++i) {
        int u = 0, v = 0;
        if (scanf("%d %d", &u, &v) != 2) break;
        if (u < 1 || u > n || v < 1 || v > n || u == v) continue;
        addEdge(u, v);
    }
    for (int i = 1; i <= n; ++i) match_[i] = -1;

    int cnt = 0;
    for (int i = 1; i <= n; ++i)
        if (match_[i] == -1 && findPath(i)) ++cnt;

    // 输出
    static char out[MAXN * 12];
    int len = 0;
    {
        char t[12]; int tl = 0; int x = cnt;
        if (x == 0) t[tl++] = '0';
        while (x > 0) { t[tl++] = (char)('0' + x % 10); x /= 10; }
        while (tl > 0) out[len++] = t[--tl];
        out[len++] = '\n';
    }
    for (int i = 1; i <= n; ++i) {
        int x = match_[i] == -1 ? 0 : match_[i];
        char t[12]; int tl = 0;
        if (x == 0) t[tl++] = '0';
        while (x > 0) { t[tl++] = (char)('0' + x % 10); x /= 10; }
        while (tl > 0) out[len++] = t[--tl];
        out[len++] = (i == n) ? '\n' : ' ';
    }
    fwrite(out, 1, (size_t)len, stdout);
    return 0;
}
