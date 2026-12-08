// UOJ #284 快乐游戏鸡 —— v2: 每 s 维护「按层 max-w 阶梯」M_k = max{w[u]: dist(s,u)<=k}
//
// 查询改写: ans = L + K*D* - sum_{k<K} M_k,  K = min{k: M_k >= D*}
//   => ans = L + K*D* - (阶梯在 [dep[s]+1, d*-1] 上的面积),  d* = dep[s]+K
// 阶梯表示: 单调递增序列 (d, v)（d=绝对深度, v=按深度前缀 max 的当前值）,
//   F(d)=v 对 d in [d_j, d_{j+1}-1]; 面积 S = sum v_j*(d_{j+1}-d_j) 可合并维护.
// 合并: 阶梯(s) = prefixmax( 并集_{儿子 c} ( 阶梯(c) ∪ {(dep[c], w[c])} ) )
//   => 小到大合并: 重儿子(最高)的 treap 直接当底, 其余儿子整条阶梯逐条 insert.
//   高度重链: 轻儿子 c 的阶梯长度 <= height(c)+1 = 它开的那条链长, 各链互斥 => 总 insert O(n).
// treap 支持 split-by-depth / split-by-value / merge, 各 O(log n); 每问一次 splitV + merge.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

typedef long long ll;

static int n, q;

// ---------------- fast input ----------------
static char *ibuf; static size_t ipos, ilen;
static inline int readInt() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9')) ipos++;
    if (ipos >= ilen) return 0;
    int x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { x = x * 10 + (ibuf[ipos] - '0'); ipos++; }
    return x;
}

// ---------------- staircase treap (index 0 = null) ----------------
struct TN { int l, r, pri, d, v, fD, lD, lV; ll S; };
static std::vector<TN> T(1);
static int freeHead = 0;
static unsigned long long rngState = 88172645463325252ULL;
static inline unsigned rnd() {
    rngState ^= rngState << 13; rngState ^= rngState >> 7; rngState ^= rngState << 17;
    return (unsigned)(rngState >> 16);
}

static inline void pull(int x) {
    TN &t = T[x];
    int L = t.l, R = t.r;
    t.fD = L ? T[L].fD : t.d;
    t.lD = R ? T[R].lD : t.d;
    t.lV = R ? T[R].lV : t.v;
    ll s = 0;
    if (L) s += T[L].S + (ll)T[L].lV * (t.d - T[L].lD);
    if (R) s += T[R].S + (ll)t.v * (T[R].fD - t.d);
    t.S = s;
}

static inline int newNode(int d, int v) {
    int x;
    if (freeHead) { x = freeHead; freeHead = T[x].l; }
    else { x = (int)T.size(); T.push_back(TN()); }
    TN &t = T[x];
    t.l = t.r = 0; t.d = d; t.v = v; t.fD = t.lD = d; t.lV = v; t.S = 0; t.pri = (int)rnd();
    return x;
}

static void splitD(int t, int key, int &a, int &b) {   // a: d < key, b: d >= key
    if (!t) { a = b = 0; return; }
    if (T[t].d < key) { a = t; splitD(T[t].r, key, T[t].r, b); }
    else { b = t; splitD(T[t].l, key, a, T[t].l); }
    pull(t);
}
static void splitV(int t, int x, int &a, int &b) {     // a: v < x, b: v >= x (v 沿中序严格递增)
    if (!t) { a = b = 0; return; }
    if (T[t].v < x) { a = t; splitV(T[t].r, x, T[t].r, b); }
    else { b = t; splitV(T[t].l, x, a, T[t].l); }
    pull(t);
}
static int mergeT(int a, int b) {
    if (!a || !b) return a | b;
    if (T[a].pri > T[b].pri) { T[a].r = mergeT(T[a].r, b); pull(a); return a; }
    T[b].l = mergeT(a, T[b].l); pull(b); return b;
}

static void freeTree(int t) {   // 归还到 free list
    if (!t) return;
    int l = T[t].l, r = T[t].r;
    T[t].l = freeHead; freeHead = t;
    freeTree(l); freeTree(r);
}

// 把点 (d,v) 并入阶梯: 前驱值 >= v 则无影响; 否则 v 覆盖之后值 <= v 的整段
static int insertPoint(int root, int d, int v) {
    int A, B; splitD(root, d, A, B);
    if (A && T[A].lV >= v) return mergeT(A, B);
    int B1, B2; splitV(B, v + 1, B1, B2);
    freeTree(B1);
    int x = newNode(d, v);
    return mergeT(A, mergeT(x, B2));
}

// 把 src 整条阶梯逐点并入 base, 释放 src
static void absorb(int &base, int src) {
    if (!src) return;
    int l = T[src].l, r = T[src].r, d = T[src].d, v = T[src].v;
    T[src].l = freeHead; freeHead = src;
    absorb(base, l);
    base = insertPoint(base, d, v);
    absorb(base, r);
}

int main() {
    ibuf = (char*)malloc(1 << 25);
    ilen = fread(ibuf, 1, 1 << 25, stdin);
    ipos = 0;
    n = readInt();
    std::vector<int> w(n + 1), par(n + 1, 0), dep(n + 1, 0), height(n + 1, 0), st(n + 1, 0);
    std::vector<int> head(n + 1, -1), nxt(n, -1), to(n, 0);
    for (int i = 1; i <= n; i++) w[i] = readInt();
    int ec = 0;
    for (int i = 2; i <= n; i++) {
        int p = readInt();
        par[i] = p; dep[i] = dep[p] + 1;
        to[ec] = i; nxt[ec] = head[p]; head[p] = ec++;
    }

    int LOG = 1; while ((1 << LOG) <= n) LOG++;
    std::vector<std::vector<int> > up(LOG, std::vector<int>(n + 1, 0)), mx(LOG, std::vector<int>(n + 1, 0));
    for (int v = 1; v <= n; v++) { up[0][v] = par[v]; mx[0][v] = w[v]; }
    for (int k = 1; k < LOG; k++)
        for (int v = 1; v <= n; v++) {
            int m = up[k - 1][v];
            up[k][v] = up[k - 1][m];
            int a = mx[k - 1][v], b = mx[k - 1][m];
            mx[k][v] = a > b ? a : b;
        }

    q = readInt();
    std::vector<int> qHead(n + 1, -1), qNext(q), qD(q, 0), qL(q, 0);
    std::vector<ll> ansv(q, 0);
    for (int qi = 0; qi < q; qi++) {
        int s = readInt(), t = readInt();
        int L = dep[t] - dep[s];
        int Dstar = 0;
        if (L >= 2) {                        // 内部点 = 深度 [dep[s]+1, dep[t]-1]
            int cur = par[t], rem = L - 1;
            for (int k = LOG - 1; k >= 0; k--)
                if ((rem >> k) & 1) {
                    if (mx[k][cur] > Dstar) Dstar = mx[k][cur];
                    cur = up[k][cur]; rem -= (1 << k);
                }
        }
        qD[qi] = Dstar; qL[qi] = L;
        qNext[qi] = qHead[s]; qHead[s] = qi;
    }

    for (int s = n; s >= 1; s--) {
        int heavy = 0, hh = -1;
        for (int e = head[s]; e != -1; e = nxt[e]) {
            int c = to[e];
            if (hh < 0 || height[c] > hh) { hh = height[c]; heavy = c; }
        }
        height[s] = heavy ? hh + 1 : 0;
        int root = heavy ? st[heavy] : 0;
        for (int e = head[s]; e != -1; e = nxt[e]) { int c = to[e]; root = insertPoint(root, dep[c], w[c]); }
        for (int e = head[s]; e != -1; e = nxt[e]) {
            int c = to[e];
            if (c != heavy) { if (st[c]) absorb(root, st[c]); }
            st[c] = 0;
        }
        for (int qi = qHead[s]; qi != -1; qi = qNext[qi]) {
            int Dstar = qD[qi], L = qL[qi];
            int A, B; splitV(root, Dstar, A, B);
            ll res;
            if (B) {
                int dstar = T[B].fD;
                int K = dstar - dep[s];
                ll area = A ? (T[A].S + (ll)T[A].lV * (dstar - T[A].lD)) : 0;
                res = (ll)L + (ll)K * (ll)Dstar - area;
            } else {
                res = L;                      // 仅当 Dstar==0
            }
            root = mergeT(A, B);
            ansv[qi] = res;
        }
        st[s] = root;
    }

    std::vector<char> obuf; obuf.reserve((size_t)q * 20 + 16);
    char tmp[24];
    for (int qi = 0; qi < q; qi++) {
        ll ans = ansv[qi]; int len = 0;
        if (ans == 0) tmp[len++] = '0';
        while (ans > 0) { tmp[len++] = char('0' + (int)(ans % 10)); ans /= 10; }
        while (len > 0) obuf.push_back(tmp[--len]);
        obuf.push_back('\n');
    }
    fwrite(obuf.data(), 1, obuf.size(), stdout);
    return 0;
}
