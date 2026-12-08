// UOJ #559 【NOI2020】命运   —— 标准 IO，含 main（fread 读入，无 H/grader）
//
// 【上一版为什么 97】它把 f[u][d] 存成"按深度分段常值"的游程表（K[] 段起点 + S[] 段值），
//   段数无上界：单节点段数可达 Θ(dep)，总和 R 可达 Θ(n^2)。构造：链 + 约束 (w-k, w)，
//   req[w]=dep(w)-k 随深度递增且互不相同，浅层节点被迫把整条链的断点全部原样带上。
//
// 【本版视角】不再存"段"，而是把 f[u][d] 当成"深度下标的函数"，用线段树整体运算：
//   转移   f[u][d] = [d > req[u]] * ∏_v ( f[v][d] + f[v][dep(v)] )
//   每个节点表示的函数 = 本区间常量 b + 子结构（空子节点 = 0），于是
//     ① 整体加常数 c_v  -> 根节点 b += c_v，O(1)（不再逐段扫）
//     ② 两函数点乘      -> 线段树合并：只在两棵树都存在的部分递归，单侧为空时 O(1) 打乘标记，
//                          被吃掉的节点进自由链，总代价均摊 O(总节点数) = O(n log n)
//     ③ 前缀清零 [0,req] -> 整段落在前缀的子树直接丢弃（回收），跨界处把本节点常量下推
//   复杂度 O(n log n)，与树形、约束分布、以及"段数"完全无关；无递归爆栈风险（递归深度 = log N）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

static const int MOD = 998244353;

namespace fastio {
static const int BUFSZ = 1 << 20;
static char buf[BUFSZ];
static int bl = 0, bp = 0;
inline int gc() {
    if (bp == bl) {
        bl = (int)fread(buf, 1, BUFSZ, stdin);
        bp = 0;
        if (bl <= 0) return -1;
    }
    return (unsigned char)buf[bp++];
}
inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = (int)v;
    return true;
}
} // namespace fastio
using namespace fastio;

// ---------- 稀疏线段树：节点存"本区间常量 b" + 子结构（空子节点 = 0） ----------
// 下标 = 深度 0..N；树在 [l,r] 上表示的函数值 = b[x] + (子结构在该点的值)
static int N = 0;
static std::vector<int> lc, rc, bs, tmul, freeNext;
static int used = 1, freeHead = -1, cap = 0;   // 0 = null

static void poolInit() {
    cap = 1 << 16;
    lc.assign(cap, 0); rc.assign(cap, 0); bs.assign(cap, 0);
    tmul.assign(cap, 1); freeNext.assign(cap, 0);
}
static void poolGrow() {
    int ncap = cap * 2;
    lc.resize(ncap); rc.resize(ncap); bs.resize(ncap);
    tmul.resize(ncap); freeNext.resize(ncap);
    cap = ncap;
}
static inline int newNode(int v) {
    int x;
    if (freeHead >= 0) { x = freeHead; freeHead = freeNext[x]; }
    else { if (used == cap) poolGrow(); x = used++; }
    lc[x] = 0; rc[x] = 0; bs[x] = v; tmul[x] = 1;
    return x;
}
static inline void freeNode(int x) { freeNext[x] = freeHead; freeHead = x; }
static void freeSub(int x) {
    if (!x) return;
    std::vector<int> stk;
    stk.push_back(x);
    while (!stk.empty()) {
        int y = stk.back(); stk.pop_back();
        if (lc[y]) stk.push_back(lc[y]);
        if (rc[y]) stk.push_back(rc[y]);
        freeNode(y);
    }
}
static inline void applyMul(int x, int m) {
    if (!x || m == 1) return;
    bs[x] = (int)((long long)bs[x] * m % MOD);
    tmul[x] = (int)((long long)tmul[x] * m % MOD);
}
static inline void pushMul(int x) {
    if (tmul[x] != 1) {
        int m = tmul[x]; tmul[x] = 1;
        applyMul(lc[x], m); applyMul(rc[x], m);
    }
}
// 给整棵子树加常数 c（空节点则建成"整段常量 c"）
static inline int addConstNode(int x, int c) {
    if (!c) return x;
    if (!x) return newNode(c);
    bs[x] += c; if (bs[x] >= MOD) bs[x] -= MOD;
    return x;
}

// 建出 [ql..qr] 上为 1、其余为 0 的树
static int build(int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return newNode(1);
    int mid = (l + r) >> 1;
    int a = build(l, mid, ql, qr);
    int b = build(mid + 1, r, ql, qr);
    if (!a && !b) return 0;
    int x = newNode(0);
    lc[x] = a; rc[x] = b;
    return x;
}

// 把 [0..q] 清零；跨界的节点把自身常量下推到两侧后再丢左边
static int zeroPrefix(int x, int l, int r, int q) {
    if (!x) return 0;
    if (r <= q) { freeSub(x); return 0; }
    if (l > q) return x;
    int mid = (l + r) >> 1;
    int bb = bs[x];
    pushMul(x);
    bs[x] = 0;
    if (mid <= q) {
        if (lc[x]) { freeSub(lc[x]); lc[x] = 0; }
        rc[x] = addConstNode(rc[x], bb);
        rc[x] = zeroPrefix(rc[x], mid + 1, r, q);
    } else {
        lc[x] = addConstNode(lc[x], bb);          // 左子跨界：先把本节点常量下推，再递归
        lc[x] = zeroPrefix(lc[x], l, mid, q);
        rc[x] = addConstNode(rc[x], bb);
    }
    if (!lc[x] && !rc[x]) { freeNode(x); return 0; }
    return x;
}

static int pointQuery(int x, int l, int r, int idx) {
    int acc = 0;
    while (x && l < r) {
        acc += bs[x]; if (acc >= MOD) acc -= MOD;
        pushMul(x);
        int mid = (l + r) >> 1;
        if (idx <= mid) { x = lc[x]; r = mid; }
        else { x = rc[x]; l = mid + 1; }
    }
    if (x) { acc += bs[x]; if (acc >= MOD) acc -= MOD; }
    return acc;
}

// 返回树 T：T(d) = s1*TB(d) + s2*TA(d) + TA(d)*TB(d)。B 被吃掉。
static int mergeP(int A, int B, int s1, int s2, int l, int r) {
    if (!A) { if (!B) return 0; applyMul(B, s1); return B; }
    if (!B) { applyMul(A, s2); return A; }
    int ba = bs[A], bb = bs[B];
    {
        long long t = (long long)s1 * bb + (long long)s2 * ba + (long long)ba * bb;
        bs[A] = (int)(t % MOD);
    }
    if (l == r) { freeNode(B); return A; }
    pushMul(A); pushMul(B);
    int mid = (l + r) >> 1;
    int ns1 = s1 + ba; if (ns1 >= MOD) ns1 -= MOD;
    int ns2 = s2 + bb; if (ns2 >= MOD) ns2 -= MOD;
    lc[A] = mergeP(lc[A], lc[B], ns1, ns2, l, mid);
    rc[A] = mergeP(rc[A], rc[B], ns1, ns2, mid + 1, r);
    freeNode(B);
    if (!lc[A] && !rc[A] && bs[A] == 0) { freeNode(A); return 0; }
    return A;
}

int main() {
    int n;
    if (!readInt(n)) return 0;

    std::vector<int> eu, ev;
    std::vector<int> deg(n + 1, 0);
    if (n > 1) { eu.resize(n - 1); ev.resize(n - 1); }
    for (int i = 0; i + 1 < n; ++i) {
        int x, y;
        readInt(x); readInt(y);
        eu[i] = x; ev[i] = y;
        ++deg[x]; ++deg[y];
    }
    std::vector<int> start(n + 2, 0);
    for (int i = 1; i <= n; ++i) start[i + 1] = start[i] + deg[i];
    std::vector<int> adj(2 * (size_t)(n > 1 ? n - 1 : 0));
    {
        std::vector<int> pos(n + 1);
        for (int i = 1; i <= n; ++i) pos[i] = start[i];
        for (int i = 0; i + 1 < n; ++i) {
            adj[pos[eu[i]]++] = ev[i];
            adj[pos[ev[i]]++] = eu[i];
        }
    }
    std::vector<int>().swap(eu);
    std::vector<int>().swap(ev);

    std::vector<int> par(n + 1, 0), dep(n + 1, 0), ord;
    ord.reserve(n);
    std::vector<char> vis(n + 1, 0);
    std::vector<int> q(n);
    int qh = 0, qt = 0, maxdep = 0;
    q[qt++] = 1; vis[1] = 1;
    while (qh < qt) {
        int u = q[qh++];
        ord.push_back(u);
        for (int e = start[u]; e < start[u + 1]; ++e) {
            int w = adj[e];
            if (!vis[w]) {
                vis[w] = 1; par[w] = u; dep[w] = dep[u] + 1;
                if (dep[w] > maxdep) maxdep = dep[w];
                q[qt++] = w;
            }
        }
    }
    std::vector<char>().swap(vis);
    std::vector<int>().swap(q);

    // 同一个 b 只留最深的 a（条件最强）：路径 (a,b) 被满足 <=> M[b] > dep(a)
    std::vector<int> req(n + 1, -1);
    int m = 0;
    if (readInt(m)) {
        for (int t = 0; t < m; ++t) {
            int u, v;
            if (!readInt(u)) break;
            readInt(v);
            if (u < 1 || u > n || v < 1 || v > n) continue;
            if (dep[u] > req[v]) req[v] = dep[u];
        }
    }

    N = maxdep;
    poolInit();

    std::vector<int> root(n + 1, 0);
    for (int idx = n - 1; idx >= 0; --idx) {
        int u = ord[idx];
        int first = -1;
        for (int e = start[u]; e < start[u + 1]; ++e) {
            int w = adj[e];
            if (par[w] == u) { first = w; break; }
        }
        int acc = 0;
        if (first < 0) {
            if (req[u] < 0) acc = newNode(1);          // 恒 1
            else {
                int lo = req[u] + 1, hi = dep[u];
                acc = (lo > hi) ? 0 : build(0, N, lo, hi);   // 1 只在 (req, dep]
            }
        } else {
            int v = first;
            int cv = pointQuery(root[v], 0, N, dep[v]);      // f[v][dep(v)]
            acc = addConstNode(root[v], cv);                 // f[v] + c_v
            root[v] = 0;
            for (int e = start[u]; e < start[u + 1]; ++e) {
                int w = adj[e];
                if (par[w] != u || w == v) continue;
                int cw = pointQuery(root[w], 0, N, dep[w]);
                int t2 = addConstNode(root[w], cw);
                acc = mergeP(acc, t2, 0, 0, 0, N);
                root[w] = 0;
            }
        }
        if (req[u] >= 0) acc = zeroPrefix(acc, 0, N, req[u]);
        root[u] = acc;
    }

    int ans = pointQuery(root[1], 0, N, 0);
    printf("%d\n", ans);
    return 0;
}
