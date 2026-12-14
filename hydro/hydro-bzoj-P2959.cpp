#include <bits/stdc++.h>
using namespace std;

/* bzoj P2959 / 长跑
 * 机位 1..n，三种事件：
 *   1 A B  在 A、B 之间修一条跑道（无向、可重边、可自环）
 *   2 A B  A 点刷卡机台数改为 B
 *   3 A B  若从 A 不能到达 B 输出 -1，否则输出可刷卡的最多次数
 * 一张边双连通分量（2-edge-connected）内，按 Robbins 定理可定向成强连通，
 * 因此从入口能把分量内所有点全部刷一遍再出去。
 * 于是答案 = 桥树（把每个边双缩成一个点）上 A 所在点到 B 所在点的路径点权和。
 * 加边只会合并边双 => 用 LCT 维护桥树 + 并查集做缩点：
 *   1) 不同连通块：LCT link；
 *   2) 同连通块不同分量：把桥树上 u..v 路径整段缩成一点（每个点只被缩一次，
 *      摊还 O(n)），路径信息通过 access 后的 splay 子树遍历得到。
 * 复杂度 O((n+m) log n)，空间 O(n)。
 */

static const int MAXN = 150005;

static int n, m;
static int par[MAXN];                 /* 缩点并查集：点 -> 当前分量代表 */
static int cc[MAXN];                  /* 连通性并查集 */
static int lc[MAXN], rc[MAXN], fa[MAXN];
static int rev[MAXN];
static long long val[MAXN], sumv[MAXN];  /* 分量点权 / splay 子树和 */
static int wt[MAXN];                     /* 原始点权 */
static int stk[MAXN], stk2[MAXN], nodes[MAXN];

static inline int fd(int x) {
    int r = x;
    while (par[r] != r) r = par[r];
    while (par[x] != r) { int t = par[x]; par[x] = r; x = t; }
    return r;
}
static inline int fc(int x) {
    int r = x;
    while (cc[r] != r) r = cc[r];
    while (cc[x] != r) { int t = cc[x]; cc[x] = r; x = t; }
    return r;
}
static inline void pushup(int x) {
    sumv[x] = sumv[lc[x]] + sumv[rc[x]] + val[x];
}
static inline void applyrev(int x) {
    if (!x) return;
    rev[x] ^= 1;
    int t = lc[x]; lc[x] = rc[x]; rc[x] = t;
}
static inline void pushdown(int x) {
    if (rev[x]) { applyrev(lc[x]); applyrev(rc[x]); rev[x] = 0; }
}
static inline int isroot(int x) {
    int y = fd(fa[x]);
    return lc[y] != x && rc[y] != x;
}
static void rotate(int x) {
    int y = fd(fa[x]);
    int z = fd(fa[y]);
    int k = (rc[y] == x) ? 1 : 0;
    if (!isroot(y)) {
        if (lc[z] == y) lc[z] = x;
        else rc[z] = x;
    }
    fa[x] = z;
    if (k) {
        rc[y] = lc[x];
        if (lc[x]) fa[lc[x]] = y;
        lc[x] = y;
    } else {
        lc[y] = rc[x];
        if (rc[x]) fa[rc[x]] = y;
        rc[x] = y;
    }
    fa[y] = x;
    pushup(y);
    pushup(x);
}
static void splay(int x) {
    int top = 0;
    stk[++top] = x;
    for (int y = x; !isroot(y); ) { y = fd(fa[y]); stk[++top] = y; }
    while (top) pushdown(stk[top--]);
    while (!isroot(x)) {
        int y = fd(fa[x]);
        int z = fd(fa[y]);
        if (!isroot(y)) {
            if ((lc[y] == x) == (lc[z] == y)) rotate(y);
            else rotate(x);
        }
        rotate(x);
    }
}
static void access(int x) {
    int y = 0;
    while (x) {
        splay(x);
        rc[x] = y;
        pushup(x);
        y = x;
        x = fd(fa[x]);
    }
}
static void makeroot(int x) {
    access(x);
    splay(x);
    applyrev(x);
}
/* 把桥树上 u..v 路径缩成一个点，代表为 v */
static void contract(int u, int v) {
    makeroot(u);
    access(v);
    splay(v);
    long long tot = 0;
    int top = 0, cnt = 0;
    stk2[top++] = v;
    while (top) {
        int x = stk2[--top];
        pushdown(x);
        tot += val[x];
        nodes[cnt++] = x;
        if (lc[x]) stk2[top++] = lc[x];
        if (rc[x]) stk2[top++] = rc[x];
    }
    for (int i = 0; i < cnt; i++) {
        int x = nodes[i];
        par[x] = v;
        lc[x] = rc[x] = 0;
        val[x] = 0;
        sumv[x] = 0;
        rev[x] = 0;
    }
    par[v] = v;
    lc[v] = rc[v] = 0;
    fa[v] = 0;
    rev[v] = 0;
    val[v] = tot;
    sumv[v] = tot;
}

static char ibuf[1 << 25];
static int ipos = 0, ilen = 0;
static inline int readint() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9') && ibuf[ipos] != '-') ipos++;
    if (ipos >= ilen) return -1;
    int sgn = 1;
    if (ibuf[ipos] == '-') { sgn = -1; ipos++; }
    int x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        x = x * 10 + (ibuf[ipos] - '0');
        ipos++;
    }
    return sgn * x;
}

int main() {
    ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
    n = readint();
    m = readint();
    if (n < 0 || m < 0) return 0;
    for (int i = 1; i <= n; i++) {
        int w = readint();
        if (w < 0) w = 0;
        wt[i] = w;
        val[i] = w;
        sumv[i] = w;
        par[i] = i;
        cc[i] = i;
        lc[i] = rc[i] = fa[i] = 0;
        rev[i] = 0;
    }
    lc[0] = rc[0] = fa[0] = 0;
    val[0] = 0;
    sumv[0] = 0;
    rev[0] = 0;
    par[0] = 0;
    cc[0] = 0;
    for (int q = 0; q < m; q++) {
        int P = readint();
        int A = readint();
        int B = readint();
        if (P < 0) break;
        if (P == 1) {
            if (A < 1 || A > n || B < 1 || B > n) continue;
            int ra = fd(A), rb = fd(B);
            if (ra == rb) continue;
            int ca = fc(A), cb = fc(B);
            if (ca != cb) {
                cc[ca] = cb;
                makeroot(ra);
                fa[ra] = rb;
            } else {
                contract(ra, rb);
            }
        } else if (P == 2) {
            if (A < 1 || A > n) continue;
            int r = fd(A);
            long long d = (long long)B - (long long)wt[A];
            wt[A] = B;
            if (d != 0) {
                access(r);
                splay(r);
                val[r] += d;
                pushup(r);
            }
        } else {
            if (A < 1 || A > n || B < 1 || B > n) continue;
            if (fc(A) != fc(B)) {
                putchar_unlocked('-');
                putchar_unlocked('1');
                putchar_unlocked('\n');
            } else {
                int ra = fd(A), rb = fd(B);
                makeroot(ra);
                access(rb);
                splay(rb);
                long long ans = sumv[rb];
                if (ans == 0) {
                    putchar_unlocked('0');
                    putchar_unlocked('\n');
                } else {
                    char tmp[24];
                    int t = 0;
                    while (ans > 0) { tmp[t++] = (char)('0' + (int)(ans % 10)); ans /= 10; }
                    while (t > 0) putchar_unlocked(tmp[--t]);
                    putchar_unlocked('\n');
                }
            }
        }
    }
    return 0;
}
