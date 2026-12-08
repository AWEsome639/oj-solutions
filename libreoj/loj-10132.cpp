// LibreOJ #10132 「一本通 4.4 例 3」异象石
// 维护一个点集 S（存在异象石的点），支持插入、删除，每次询问：
//   使 S 中所有点连通的最小边集总长度（树上唯一的最小连通子树 T_S 的权 W）。
//
// ── 结论（自己推的，不引外部结论）───────────────────────────────────────────
//   把 S 按 dfs 序（preorder）排成环 v_1 < v_2 < … < v_k < v_1（dfn 单调），
//   则   W = ½ · Σ_{i=1..k} dist(v_i, v_{i+1})   （v_{k+1}=v_1）。
//
//   证明：
//   (1) 定义环序闭合游走 v_1→v_2→…→v_k→v_1，每段走树上唯一路径。其总长
//       L = Σ dist(v_i,v_{i+1})；每个 v_i ∈ T_S 且树上路径唯一 ⇒ 游走整体落在 T_S 内。
//   (2) 任取 T_S 的一条边 e，删去后树分两侧 A、B。因为 T_S 是"所有 S 内点对路径的并"，
//       e 必落在某个 S 点对的路径上 ⇒ A、B 两侧各至少有一个 S 中的点。
//   (3) 关键一步（dfn 序的全部作用）：以 dfs 序排序后，任一子树 subtree(c) 的节点在
//       dfn 上连续 ⇒ S ∩ subtree(c) 在环序里落在一段连续（可含环绕）的下标区间上。
//       由 (2) 该区间两侧都非空 ⇒ 区间在环上恰有 2 个"进/出"断点，
//       即 e 被闭合游走恰好跨过 2 次。
//       若不按 dfn 而按任意顺序排，只能得到"≥2"（区间可能碎成多段），无法定值 —— 这正是
//       结论必须要 dfn 序的原因。
//   (4) 跨 0 次的边（T_S 之外）不计入；跨 2 次的边恰是 T_S 的边。于是
//       L = 2 · Σ_{e ∈ T_S} w(e) = 2W ⇒ W = L/2。
//   (5) L 恒为偶数（= 2W），故 L/2 是精确整除，没有任何 clamp / 取整修补；W 用 64 位存。
//   (6) 端点自检：|S|=0 ⇒ L=0 ⇒ W=0；|S|=1 ⇒ 环上只与自己相邻 ⇒ L=0 ⇒ W=0；
//       |S|=2 = {u,v} ⇒ L = 2·dist(u,v) ⇒ W = dist(u,v)，与"路径即最小连通子树"一致。
//       |S|=n（全点）⇒ T_S 是整棵树 ⇒ W = 全部边长之和，闭合公式给出同样的值。
//
// ── 增量维护 ────────────────────────────────────────────────────────────────
//   插入 x（不在 S 中）：p、s 为 x 在环序上的前驱、后继，
//       ΔL = dist(p,x) + dist(x,s) − dist(p,s)。
//   删除 x（在 S 中）：同一式子反号。答案 = L/2。
//   |S|=0 时插入：p = s = x，ΔL = 0；|S|=1 时插入：p = s = 该点，ΔL = 2·dist，均自洽。
//
// 复杂度：预处理 O(n log n)（倍增表 + 迭代 dfs），每个事件 O(log n)（set 前后驱 + LCA），
//         空间 O(n log n)。n, m ≤ 1e5，z ≤ 1e9 ⇒ 答案 ≤ 1e14，long long 足够。
// 编译：g++ -std=c++14 -O2 -I/tmp/gshim -o /tmp/loj10132 work/easy/loj-10132.cpp

#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;

static int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], wt[MAXN << 1], ecnt = 0;
static int dfn[MAXN], dep[MAXN], par[MAXN], timer = 0;
static long long distRoot[MAXN];
static int LOGN = 1;                 // 2^LOGN > n，n ≤ 1e5 ⇒ LOGN ≤ 17（远小于 31，无移位 UB）
static vector<int> up[18];           // up[j][v] = v 的 2^j 级祖先

static inline void addEdge(int u, int v, int w) {
    ++ecnt;
    to[ecnt] = v;
    wt[ecnt] = w;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

// 迭代 dfs：栈内按"弹出即 preorder"给 dfn，避免 n=1e5 的链把递归栈打爆
static void initTree(int n) {
    LOGN = 1;
    while ((1LL << LOGN) <= (long long)n) ++LOGN;   // 1LL 防 int 溢出；LOGN ≤ 17
    for (int j = 0; j < LOGN; ++j) up[j].assign(n + 1, 0);

    static int stk[MAXN];
    int top = 0;
    timer = 0;
    par[1] = 0;
    dep[1] = 0;
    distRoot[1] = 0;
    stk[top++] = 1;
    while (top) {
        int u = stk[--top];
        dfn[u] = ++timer;                       // 弹出顺序 = preorder
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            distRoot[v] = distRoot[u] + (long long)wt[e];
            stk[top++] = v;
        }
    }

    for (int v = 1; v <= n; ++v) up[0][v] = par[v];
    for (int j = 1; j < LOGN; ++j)
        for (int v = 1; v <= n; ++v) up[j][v] = up[j - 1][up[j - 1][v]];
}

static inline int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int diff = dep[u] - dep[v];
    for (int j = 0; j < LOGN; ++j)
        if ((diff >> j) & 1) u = up[j][u];      // j < LOGN ≤ 17，移位安全
    if (u == v) return u;
    for (int j = LOGN - 1; j >= 0; --j)
        if (up[j][u] != up[j][v]) { u = up[j][u]; v = up[j][v]; }
    return par[u];
}

static inline long long dist(int u, int v) {
    int g = lca(u, v);
    return distRoot[u] + distRoot[v] - 2LL * distRoot[g];
}

struct CmpDfn {
    bool operator()(int a, int b) const { return dfn[a] < dfn[b]; }
};

// ── 快速读入 ───────────────────────────────────────────────────────────────
static char ibuf[1 << 16];
static int ilen = 0, ipos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readTok() {          // 读下一个非空白字符
    int c = gc();
    while (c != -1 && (c == ' ' || c == '\n' || c == '\r' || c == '\t')) c = gc();
    return c;
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    return v;
}

int main() {
    int n = readInt();
    for (int i = 1; i < n; ++i) {
        int x = readInt(), y = readInt(), z = readInt();
        addEdge(x, y, z);
        addEdge(y, x, z);
    }
    initTree(n);

    set<int, CmpDfn> S;
    long long L = 0;                   // 环上相邻两点距离之和 = 2W
    int m = readInt();
    for (int qi = 0; qi < m; ++qi) {
        int op = readTok();
        if (op == '?') {               // 询问
            printf("%lld\n", L / 2);
            continue;
        }
        int x = readInt();
        if (op == '+') {               // 出现异象石
            if (S.empty()) { S.insert(x); continue; }   // ΔL = 0
            set<int, CmpDfn>::iterator it = S.lower_bound(x);
            int s = (it == S.end()) ? *S.begin() : *it;                     // 后继（环）
            int p = (it == S.begin()) ? *S.rbegin() : *prev(it);            // 前驱（环）
            L += dist(p, x) + dist(x, s) - dist(p, s);
            S.insert(x);
        } else {                       // 异象石被摧毁
            set<int, CmpDfn>::iterator it = S.find(x);
            set<int, CmpDfn>::iterator nit = next(it);
            if (nit == S.end()) nit = S.begin();
            set<int, CmpDfn>::iterator pit = (it == S.begin()) ? prev(S.end()) : prev(it);
            int s = *nit, p = *pit;
            L -= dist(p, x) + dist(x, s) - dist(p, s);
            S.erase(it);
        }
    }
    return 0;
}
