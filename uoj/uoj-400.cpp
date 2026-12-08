// UOJ #400 【CTSC2018】暴力写挂
// 求 max_{1<=x<=y<=n} dep(x)+dep(y)-dep(lca_T(x,y))-dep'(lca_T'(x,y))
//
// Model: 2*value = dep(x)+dep(y)+dist_T(x,y) - 2*dep'(lca_T'(x,y))
//   边分治(centroid-edge) T：一边的 x 用 dep(x)+dist(x,p)，另一边的 y 用 dep(y)+dist(q,y)
//   跨切边的点对 dist_T(x,y)=dist(x,p)+w+dist(q,y) 可分。
//   T' 上建虚树，自底向上合并两个集合 -> 每对点恰在 lca' 处结算。
// 三度化 T（插 0 权虚点）保证边分治平衡（每层 <= 2/3）。
// 复杂度 O(n log^2 n)，答案用 long long（|v|<=2017011328, n<=366666 => 上界约 1.5e15）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <algorithm>

typedef long long ll;
static const ll NEG = -(1LL << 60);

// ---------------- fast input ----------------
static char *ibuf;
static size_t ipos = 0, ilen = 0;
static inline int igetc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, 1 << 20, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static inline ll readll() {
    int c = igetc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = igetc();
    if (c == -1) { fprintf(stderr, "FATAL: unexpected EOF while reading\n"); abort(); }
    int neg = 0;
    if (c == '-') { neg = 1; c = igetc(); }
    ll x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = igetc();
    }
    return neg ? -x : x;
}

static int n;  // 原始点数
static const ll VMAX = (ll)2017011328LL;

// ---------------- 第二棵树 T'：邻接 + dfn/dep + 欧拉序 RMQ ----------------
static std::vector<int> t2head, t2nxt, t2to;
static std::vector<ll> t2w;
static int t2cnt = 0;
static std::vector<int> tdfn, tfirst, tpar2;
static std::vector<ll> tdep;   // 加权深度（题目定义）
static std::vector<int> tcnt;  // 结构深度（边数），RMQ 用它比较
static std::vector<int> teuler;
static int *stt = NULL, *lgt = NULL;
static int E = 0, LOGT = 0;

static inline void t2add(int u, int v, ll w) {
    t2to[t2cnt] = v; t2w[t2cnt] = w; t2nxt[t2cnt] = t2head[u]; t2head[u] = t2cnt++;
}

static void buildT2() {
    std::vector<int> it(t2head);  // 每条出边的游标
    std::vector<int> stk;
    stk.reserve(64);
    int timer = 0;
    tdep[1] = 0; tcnt[1] = 0; tpar2[1] = 0; tdfn[1] = timer++;
    tfirst[1] = 0;
    teuler.push_back(1);
    stk.push_back(1);
    while (!stk.empty()) {
        int u = stk.back();
        int &e = it[u];
        while (e != -1 && t2to[e] == tpar2[u]) e = t2nxt[e];
        if (e == -1) {
            stk.pop_back();
            if (!stk.empty()) teuler.push_back(stk.back());
        } else {
            int v = t2to[e]; ll w = t2w[e]; e = t2nxt[e];
            tpar2[v] = u; tdep[v] = tdep[u] + w; tcnt[v] = tcnt[u] + 1; tdfn[v] = timer++;
            tfirst[v] = (int)teuler.size();
            teuler.push_back(v);
            stk.push_back(v);
        }
    }
    E = (int)teuler.size();
    if (E != 2 * n - 1) { fprintf(stderr, "FATAL: euler size %d, expect %d\n", E, 2 * n - 1); abort(); }
    LOGT = 1;
    while ((1 << LOGT) <= E) LOGT++;
    lgt = (int *)malloc(sizeof(int) * (size_t)(E + 1));
    lgt[0] = 0; lgt[1] = 0;
    for (int i = 2; i <= E; i++) lgt[i] = lgt[i >> 1] + 1;
    stt = (int *)malloc(sizeof(int) * (size_t)LOGT * (size_t)E);
    if (!stt || !lgt) { fprintf(stderr, "FATAL: alloc fail\n"); abort(); }
    for (int i = 0; i < E; i++) stt[i] = teuler[i];
    for (int k = 1; k < LOGT; k++) {
        int half = 1 << (k - 1);
        int *prev = stt + (size_t)(k - 1) * E, *cur = stt + (size_t)k * E;
        for (int i = 0; i + (1 << k) <= E; i++) {
            int a = prev[i], b = prev[i + half];
            cur[i] = (tcnt[a] <= tcnt[b]) ? a : b;
        }
    }
}

static inline int tlca(int u, int v) {
    int a = tfirst[u], b = tfirst[v];
    if (a > b) { int t = a; a = b; b = t; }
    int k = lgt[b - a + 1];
    int x = stt[(size_t)k * E + a], y = stt[(size_t)k * E + b - (1 << k) + 1];
    return (tcnt[x] <= tcnt[y]) ? x : y;
}

// ---------------- T：原树邻接（用于建三度化树 + dep） ----------------
static std::vector<int> ohead, onxt, oto;
static std::vector<ll> ow;
static int ocnt = 0;
static inline void oadd(int u, int v, ll w) {
    oto[ocnt] = v; ow[ocnt] = w; onxt[ocnt] = ohead[u]; ohead[u] = ocnt++;
}
static std::vector<ll> depT;

// ---------------- 三度化后的树 ----------------
static std::vector<int> dhead, dnxt, dto;
static std::vector<ll> dw;
static int dcnt = 0, N2 = 0;
static inline void dadd(int u, int v, ll w) {
    dto[dcnt] = v; dw[dcnt] = w; dnxt[dcnt] = dhead[u]; dhead[u] = dcnt++;
}

static void buildDummy() {
    // 先求原树的 parent / 顺序（迭代 BFS）
    std::vector<int> par(n + 1, 0), order;
    order.reserve(n);
    order.push_back(1);
    par[1] = 0;
    depT[1] = 0;
    for (size_t i = 0; i < order.size(); i++) {
        int u = order[i];
        for (int e = ohead[u]; e != -1; e = onxt[e]) {
            int v = oto[e];
            if (v == par[u]) continue;
            par[v] = u; depT[v] = depT[u] + ow[e];
            order.push_back(v);
        }
    }
    if ((int)order.size() != n) { fprintf(stderr, "FATAL: T not connected\n"); abort(); }
    // 统计虚点
    int dummyCnt = 0;
    for (int u = 1; u <= n; u++) {
        int deg = 0;
        for (int e = ohead[u]; e != -1; e = onxt[e]) if (oto[e] != par[u]) deg++;
        if (deg >= 2) dummyCnt += deg - 1;
    }
    N2 = n + dummyCnt;
    dhead.assign(N2 + 1, -1);
    size_t de = 2 * (size_t)(N2 - 1) + 2;
    dnxt.assign(de, -1); dto.assign(de, 0); dw.assign(de, 0);
    dcnt = 0;
    int nextDummy = n + 1;
    std::vector<int> ch;
    for (int idx = 0; idx < n; idx++) {
        int u = order[idx];
        ch.clear();
        for (int e = ohead[u]; e != -1; e = onxt[e]) {
            int v = oto[e];
            if (v == par[u]) continue;
            ch.push_back(e);
        }
        int k = (int)ch.size();
        if (k == 0) continue;
        if (k == 1) {
            int v = oto[ch[0]];
            dadd(u, v, ow[ch[0]]); dadd(v, u, ow[ch[0]]);
        } else {
            int prev = u;
            for (int j = 0; j < k; j++) {
                int v = oto[ch[j]];
                ll w = ow[ch[j]];
                int cur;
                if (j < k - 1) {
                    cur = nextDummy++;
                    dadd(prev, cur, 0); dadd(cur, prev, 0);
                } else {
                    cur = prev;
                }
                dadd(cur, v, w); dadd(v, cur, w);
                prev = cur;
            }
        }
    }
    if (nextDummy != N2 + 1) { fprintf(stderr, "FATAL: dummy count %d expect %d\n", nextDummy, N2 + 1); abort(); }
}

// ---------------- 边分治 ----------------
static std::vector<int> compOrd, compPar, compPedg, compSz;
static std::vector<int> mark;   // 连通块编号（每层换 stamp）
static int stampGen = 0;
static std::vector<int> pv;
static std::vector<ll> pdist;
static std::vector<ll> curA, curB;
static std::vector<char> inSide;
static std::vector<int> sideStamp;  // inSide 属于哪一次切边
static std::vector<int> vtpar;
static std::vector<int> Alist, Blist;

// 收集以 entry 为起点、屏蔽 entry->blk 那条边的连通块
// 在"父连通块"（mark==pstamp）内收集以 entry 为起点、屏蔽 entry->blk 的连通块，写入新 stamp
static int collectComp(int entry, int blk, int pstamp) {
    int cur = ++stampGen;
    compOrd.clear();
    compPar[entry] = 0; compPedg[entry] = -1;
    mark[entry] = cur;
    compOrd.push_back(entry);
    for (size_t i = 0; i < compOrd.size(); i++) {
        int u = compOrd[i];
        for (int e = dhead[u]; e != -1; e = dnxt[e]) {
            int v = dto[e];
            if (v == compPar[u]) continue;
            if (u == entry && v == blk) continue;
            if (mark[v] != pstamp) continue;
            compPar[v] = u; compPedg[v] = e;
            mark[v] = cur;
            compOrd.push_back(v);
        }
    }
    return cur;
}

static ll ans2 = NEG;

// 从 src 出发（屏蔽 src->blk）算 dist，并把真点按 side 收进列表
static void collectSide(int src, int blk, int side, int curMark) {
    std::vector<int> &L = (side == 0) ? Alist : Blist;
    pv[src] = 0; pdist[src] = 0;
    L.clear();
    size_t head = 0;
    static std::vector<int> bfs;  // 不可重入，但本函数内不递归
    bfs.clear();
    bfs.push_back(src);
    while (head < bfs.size()) {
        int u = bfs[head++];
        if (u <= n) { inSide[u] = (char)(side + 1); sideStamp[u] = curMark; L.push_back(u); }
        for (int e = dhead[u]; e != -1; e = dnxt[e]) {
            int v = dto[e];
            if (v == pv[u]) continue;
            if (u == src && v == blk) continue;
            if (mark[v] != curMark) continue;
            pv[v] = u; pdist[v] = pdist[u] + dw[e];
            bfs.push_back(v);
        }
    }
}

static bool cmpDfn(int a, int b) { return tdfn[a] < tdfn[b]; }

// 对当前切边两侧做虚树 DP：候选 = wcut + curA[x] + curB[y] - 2*tdeb'(lca')
static void solveCut(ll wcut, int curMark) {
    static std::vector<int> nodes;
    nodes.clear();
    for (size_t i = 0; i < Alist.size(); i++) nodes.push_back(Alist[i]);
    for (size_t i = 0; i < Blist.size(); i++) nodes.push_back(Blist[i]);
    if (nodes.size() < 2) return;
    std::sort(nodes.begin(), nodes.end(), cmpDfn);
    nodes.erase(std::unique(nodes.begin(), nodes.end()), nodes.end());
    size_t k = nodes.size();
    if (k < 2) return;
    // 相邻 LCA 也入列
    size_t base = k;
    nodes.resize(k + (k - 1));
    for (size_t i = 1; i < k; i++) nodes[base + i - 1] = tlca(nodes[i - 1], nodes[i]);
    std::sort(nodes.begin(), nodes.end(), cmpDfn);
    nodes.erase(std::unique(nodes.begin(), nodes.end()), nodes.end());
    size_t m = nodes.size();
    for (size_t i = 0; i < m; i++) {
        int u = nodes[i];
        bool fresh = (sideStamp[u] == curMark);
        curA[u] = (fresh && inSide[u] == 1) ? (depT[u] + pdist[u]) : NEG;
        curB[u] = (fresh && inSide[u] == 2) ? (depT[u] + pdist[u]) : NEG;
    }
    // 虚树父亲
    static std::vector<int> stk;
    stk.clear();
    vtpar[nodes[0]] = 0;
    stk.push_back(nodes[0]);
    for (size_t i = 1; i < m; i++) {
        int u = nodes[i];
        int l = tlca(stk.back(), u);
        while (stk.size() >= 2 && tdfn[stk[stk.size() - 2]] >= tdfn[l]) {
            vtpar[stk.back()] = stk[stk.size() - 2];
            stk.pop_back();
        }
        if (stk.back() != l) {
            vtpar[stk.back()] = l;
            stk.pop_back();
            vtpar[l] = 0;
            stk.push_back(l);
        }
        vtpar[u] = l;
        stk.push_back(u);
    }
    while (stk.size() >= 2) { vtpar[stk.back()] = stk[stk.size() - 2]; stk.pop_back(); }
    // 逆 dfn 序（= 后序）自底向上合并
    for (size_t i = m; i-- > 1;) {
        int u = nodes[i];
        int pu = vtpar[u];
        if (pu == 0) continue;
        ll a = curA[pu], b = curB[pu], au = curA[u], bu = curB[u];
        if (a > NEG / 2 && bu > NEG / 2) {
            ll cand = wcut + a + bu - 2 * tdep[pu];
            if (cand > ans2) ans2 = cand;
        }
        if (b > NEG / 2 && au > NEG / 2) {
            ll cand = wcut + b + au - 2 * tdep[pu];
            if (cand > ans2) ans2 = cand;
        }
        if (au > curA[pu]) curA[pu] = au;
        if (bu > curB[pu]) curB[pu] = bu;
    }
}

static void divide(int entry, int blk, int pstamp) {
    int curMark = collectComp(entry, blk, pstamp);
    int k = (int)compOrd.size();
    if (k < 2) return;
    for (int i = 0; i < k; i++) compSz[compOrd[i]] = 1;
    for (int i = k - 1; i >= 1; i--) compSz[compPar[compOrd[i]]] += compSz[compOrd[i]];
    int bestG = k + 1, cu = -1;
    for (int i = 1; i < k; i++) {
        int u = compOrd[i];
        int c = compSz[u];
        int g = std::max(c, k - c);
        if (g < bestG) { bestG = g; cu = u; }
    }
    if (cu < 0) return;
    int p = compPar[cu];
    int pe = compPedg[cu];      // 边 p->cu
    ll wcut = dw[pe];
    // 两侧
    collectSide(p, cu, 0, curMark);
    collectSide(cu, p, 1, curMark);
    solveCut(wcut, curMark);
    divide(p, cu, curMark);
    divide(cu, p, curMark);
}

int main() {
    ibuf = (char *)malloc(1 << 20);
    if (!ibuf) { fprintf(stderr, "FATAL: alloc\n"); abort(); }
    n = (int)readll();
    if (n <= 0) { printf("0\n"); return 0; }
    if (n > 366666) { fprintf(stderr, "FATAL: n=%d out of bound\n", n); abort(); }
    ohead.assign(n + 1, -1);
    onxt.assign(2 * (size_t)(n - 1) + 2, -1);
    oto.assign(2 * (size_t)(n - 1) + 2, 0);
    ow.assign(2 * (size_t)(n - 1) + 2, 0);
    ocnt = 0;
    for (int i = 1; i < n; i++) {
        ll x = readll(), y = readll(), v = readll();
        if (x < 1 || x > n || y < 1 || y > n) { fprintf(stderr, "FATAL: node id out of range\n"); abort(); }
        if (v > VMAX || v < -VMAX) { fprintf(stderr, "FATAL: weight out of range\n"); abort(); }
        oadd((int)x, (int)y, v); oadd((int)y, (int)x, v);
    }
    t2head.assign(n + 1, -1);
    t2nxt.assign(2 * (size_t)(n - 1) + 2, -1);
    t2to.assign(2 * (size_t)(n - 1) + 2, 0);
    t2w.assign(2 * (size_t)(n - 1) + 2, 0);
    t2cnt = 0;
    for (int i = 1; i < n; i++) {
        ll x = readll(), y = readll(), v = readll();
        if (x < 1 || x > n || y < 1 || y > n) { fprintf(stderr, "FATAL: node id out of range (T')\n"); abort(); }
        if (v > VMAX || v < -VMAX) { fprintf(stderr, "FATAL: weight out of range (T')\n"); abort(); }
        t2add((int)x, (int)y, v); t2add((int)y, (int)x, v);
    }
    depT.assign(n + 1, 0);
    tdfn.assign(n + 1, 0); tfirst.assign(n + 1, 0); tpar2.assign(n + 1, 0);
    tdep.assign(n + 1, 0); tcnt.assign(n + 1, 0);
    teuler.reserve(2 * (size_t)n);
    buildT2();
    buildDummy();
    // 特判 i==j: dep(x)-dep'(x)
    for (int x = 1; x <= n; x++) {
        ll cand2 = 2 * (depT[x] - tdep[x]);
        if (cand2 > ans2) ans2 = cand2;
    }
    pv.assign(N2 + 1, 0); pdist.assign(N2 + 1, 0);
    curA.assign(N2 + 1, NEG); curB.assign(N2 + 1, NEG); inSide.assign(N2 + 1, 0);
    sideStamp.assign(N2 + 1, -1);
    vtpar.assign(N2 + 1, 0);
    compOrd.reserve(N2 + 2); compPar.assign(N2 + 1, 0); compPedg.assign(N2 + 1, -1);
    compSz.assign(N2 + 1, 0);
    mark.assign(N2 + 1, 0);
    if (n >= 2) divide(1, 0, 0);
    if (ans2 > (ll)8e18 || ans2 < NEG / 2) { fprintf(stderr, "FATAL: overflow / no answer\n"); abort(); }
    ll ans = ans2 / 2;
    printf("%lld\n", ans);
    return 0;
}
