// LOJ-6084 「美团 CodeM 资格赛」跳格子
// 题意：n 个格子，站在 i 可选 a_i / b_i 向前跳（落点必须仍在 1..n）。从 1 出发到 n，
//       求跳法字符串（字典序）最小者；无解输出 No solution!；字典序最小串无限长输出 Infinity!。
// 做法：① 反向建图（u -> u+a_u / u+b_u 的逆边），从 n BFS 求出 can[u]=能否到 n；
//       ② 从 1 贪心：只要 a 的落点 still can 到达 n 就走 a，否则走 b；若走回访问过的点，
//          说明存在「任意长前缀都还能到 n」的无穷串，答案即 Infinity!。
#include <cstdio>
#include <cstring>

static const int MAXN = 100005;
static int a[MAXN], b[MAXN];
static int can[MAXN], vis[MAXN];
static int head[MAXN], nxt[2 * MAXN], to[2 * MAXN];
static int ecnt = 0;
static int que[MAXN];

static inline void addEdge(int v, int u) {   // 逆边：u --跳--> v，记录在 v 的邻接表
    to[ecnt] = u; nxt[ecnt] = head[v]; head[v] = ecnt++;
}

// ---- 快速读入 ----
static const int BUF = 1 << 18;
static char ibuf[BUF];
static int ilen = 0, ipos = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, BUF, stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
static inline int ri() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return -1;
    int sgn = 1;
    if (c == '-') { sgn = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return sgn * x;
}

int main() {
    int n = ri();
    if (n <= 0) return 0;
    for (int i = 1; i <= n; i++) a[i] = ri();
    for (int i = 1; i <= n; i++) b[i] = ri();
    memset(head, -1, sizeof(int) * (n + 1));
    for (int u = 1; u <= n; u++) {
        long long v1 = (long long)u + a[u];
        if (v1 >= 1 && v1 <= n) addEdge((int)v1, u);
        long long v2 = (long long)u + b[u];
        if (v2 >= 1 && v2 <= n) addEdge((int)v2, u);
    }
    int qh = 0, qt = 0;
    can[n] = 1; que[qt++] = n;
    while (qh < qt) {
        int v = que[qh++];
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            if (!can[u]) { can[u] = 1; que[qt++] = u; }
        }
    }
    if (!can[1]) { puts("No solution!"); return 0; }
    static char out[MAXN + 2];
    int len = 0, u = 1;
    while (u != n) {
        if (vis[u]) { puts("Infinity!"); return 0; }
        vis[u] = 1;
        long long va = (long long)u + a[u];
        if (va >= 1 && va <= n && can[(int)va]) { out[len++] = 'a'; u = (int)va; continue; }
        long long vb = (long long)u + b[u];
        if (vb >= 1 && vb <= n && can[(int)vb]) { out[len++] = 'b'; u = (int)vb; continue; }
        puts("No solution!"); // 理论上不可达（can[u] 为真则必有可走的后继）
        return 0;
    }
    out[len] = '\0';
    if (len) fwrite(out, 1, len, stdout);
    putchar('\n');
    return 0;
}
