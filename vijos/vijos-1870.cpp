// Vijos P1870 / SDOI2014 里面还是外面
// ---------------------------------------------------------------------------
// 题意：简单 N-多边形，在线两种操作
//   p=0 询问：给 r,x_in,y_in,x_out,y_out,x_bd,y_bd；按「上一次询问的点 (x0,y0)」
//             与「上一次的回答」选偏移：X=(r*x0+x_key) mod 1e9。
//             第一次询问把 (0,0) 当作上一次的询问（题面补充：「也就是说将 (0,0)
//             考虑为前一次的询问」），故首次 key = locate(0,0)。
//   p=1 修改：删边 (a,b)，插入新点 c，加边 (a,c)、(c,b)。保证始终是简单多边形。
//
// 题面给出的两条硬性质：
//   ①「多边形中（不包括询问点）任意两个点的 x 坐标不同，y 坐标也不同」
//      ⇒ 没有竖边（也没有横边），点定位可以安全地用竖直射线；
//   ②「对于边界上不同的直线段，保证它们只会在公共端点处相交」+「保证新图形总是
//      简单多边形」⇒ 任意两条边只在公共端点相交，因此在一段「被整条边覆盖」的
//      x 区间内，这些边的上下次序恒定。
//
// 做法：离线读出全部操作（修改与回答无关，只有询问坐标依赖回答）。
//   把出现过（初始 + 每次修改的新点）的所有顶点 x 排序去重为 xs[0..m)。
//   询问点 X 令 k = #(xs <= X)；一条边 (u,v)（x_u<x_v）被竖直射线扫到 ⟺
//   lo < k <= hi（lo/hi 为两端点 x 的下标），即半开区间 [x_lo, x_hi)。
//   把每条边的 k 区间插到线段树 [1,m] 的 O(log m) 个规范节点；
//   每个节点内按「参考 x = 该节点最左的 xs」处的 y 排序（y 相同用斜率破平），
//   询问沿根→叶子 k 的路径，在节点内数出
//     · y_at_X > Y 的活边数    —— 累加 = 穿越次数（奇偶判内外）
//     · y_at_X == Y 的那条边   —— 存在 ⇒ 点在边上
//   ★ 关键（第 6 轮修）：线段树是「离线一次建好、之后只改活/死标记」的，节点数组里
//     混着**永远不会同时存活**的边。两条边只要不同时存在，就可能在节点 x 区间内相交，
//     于是「按 REFX 排序」的数组在查询点 X 处**不再有序** ⇒ 直接二分会漏数。
//     所以分两条路：
//       · 节点全活（aliveT == cntv）⇒ 数组处处有序，二分 O(log)（无修改点走这条）
//       · 否则 ⇒ 只对「活边子序列」做次序二分（Fenwick 的 k-th select），O(log^2)
//   活边数用每节点一个 Fenwick 维护（边会被修改删掉）。
//   另外：若 X 恰等于某个顶点 x 且 Y 等于该顶点 y ⇒ 边界。必要，因为 x 极大值顶点
//   的两条邻边都向左，半开区间会把该顶点本身漏掉（奇偶仍正确，但边界会漏判）。
//
// 复杂度：修改 O(log^2)、询问 O(log^2)、内存 O(E log m)。
// ---------------------------------------------------------------------------
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
#include <utility>
using namespace std;

static const int MODC = 1000000000;
static const int MAXV = 100005;  // 顶点上限 N + 修改次数 <= 100000
static const int MAXE = 200005;  // 边上限 N + 2*修改次数 <= 150000
static const int MAXST = 400005; // 4*m+5, m <= 100000

// ------------------------------ 快速读入 ------------------------------
static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;
static inline int gch() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline bool readInt(long long &v) {
    int c = gch();
    while (c >= 0 && (c < '0' || c > '9') && c != '-') c = gch();
    if (c < 0) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gch(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gch(); }
    v = neg ? -x : x;
    return true;
}

// ------------------------------ 顶点 / 边 ------------------------------
static int nvt = 0, ecnt = 0;
static int vx[MAXV], vy[MAXV];
static int eu[MAXE], ev[MAXE]; // 规范化：vx[eu] < vx[ev]
static int idxOfV[MAXV];       // 顶点 -> xs 下标
static int xs[MAXV];           // 所有顶点 x 升序（保留重复），下标 0..m-1
static int m = 0;
// 顶点坐标编码表：x 可能重复时也能唯一定位顶点
// key = x*2^32 + (unsigned)y，对任意 int 坐标单射（含负坐标）
static const long long MOD2 = 4294967296LL;
static long long vKey[MAXV];
static int vId[MAXV];
static int vBirth[MAXV];   // 顶点出生时刻（-1 = 初始多边形；否则为第几次操作插入）
static int curOp = -1;     // 当前处理到第几次操作
static char ealive[MAXE];                  // 边是否存活
static int vertX[MAXE], vertId[MAXE], vertCnt = 0; // 竖边（两端点同 x）单独记录

static inline int dxOf(int e) { return vx[ev[e]] - vx[eu[e]]; }
static inline int dyOf(int e) { return vy[ev[e]] - vy[eu[e]]; }
// y_at_X * dx（dx>0）。X 在边的 x 区间内时值非负且 < 2e18，long long 够
static inline long long numAt(int e, long long X) {
    long long dx = dxOf(e);
    return (long long)vy[eu[e]] * dx + (long long)dyOf(e) * (X - vx[eu[e]]);
}
// sign(y_at_X - Y)，X 在边 x 区间内时 |值| < 3e18，long long 够
static inline int cmpAtY(int e, long long X, long long Y) {
    long long dx = dxOf(e);
    long long v = (long long)vy[eu[e]] * dx + (long long)dyOf(e) * (X - vx[eu[e]]) - Y * dx;
    return v > 0 ? 1 : (v < 0 ? -1 : 0);
}

static long long REFX; // 节点内排序的参考 x
static inline bool lessRef(int a, int b) {
    __int128 A = (__int128)numAt(a, REFX) * dxOf(b);
    __int128 B = (__int128)numAt(b, REFX) * dxOf(a);
    if (A != B) return A < B;
    __int128 SA = (__int128)dyOf(a) * dxOf(b);
    __int128 SB = (__int128)dyOf(b) * dxOf(a);
    return SA < SB;
}

// ------------------------------ 线段树 ------------------------------
static vector<int> lst[MAXST];
static int lof[MAXST];
static int offv[MAXST], cntv[MAXST], bitB[MAXST], aliveT[MAXST], topBit[MAXST];
static vector<int> poolE; // 各节点排好序的边 id，按节点分块
static vector<int> bitA;  // 各节点 Fenwick 拼接

static void buildAdd(int node, int l, int r, int ql, int qr, int e) {
    lof[node] = l;
    if (ql <= l && r <= qr) { lst[node].push_back(e); return; }
    int mid = (l + r) >> 1;
    if (ql <= mid) buildAdd(node << 1, l, mid, ql, qr, e);
    if (qr > mid) buildAdd(node << 1 | 1, mid + 1, r, ql, qr, e);
}

static void buildTree() {
    for (int e = 0; e < ecnt; e++) {
        if (vx[eu[e]] == vx[ev[e]]) continue; // 竖边不入树
        int a = idxOfV[eu[e]], b = idxOfV[ev[e]];
        if (a > b) { int t = a; a = b; b = t; }
        buildAdd(1, 1, m, a + 1, b, e);
    }
    for (int i = 1; i < MAXST; i++) {
        if (lst[i].empty()) { lof[i] = 0; continue; }
        REFX = xs[lof[i] - 1];
        sort(lst[i].begin(), lst[i].end(), lessRef);
    }
    int tot = 0, btot = 0;
    for (int i = 1; i < MAXST; i++) {
        if (lst[i].empty()) { offv[i] = -1; cntv[i] = 0; bitB[i] = -1; topBit[i] = 0; continue; }
        offv[i] = tot;
        cntv[i] = (int)lst[i].size();
        int tb = 1; while ((tb << 1) <= cntv[i]) tb <<= 1;
        topBit[i] = tb;
        tot += cntv[i];
        bitB[i] = btot;
        btot += cntv[i] + 1;
    }
    poolE.resize(tot);
    for (int i = 1; i < MAXST; i++) {
        if (offv[i] < 0) continue;
        memcpy(&poolE[offv[i]], lst[i].data(), sizeof(int) * lst[i].size());
        vector<int>().swap(lst[i]);
    }
    bitA.assign(btot, 0);
}

static inline void fwAdd(int node, int pos, int delta) {
    int b = bitB[node], n = cntv[node];
    for (int i = pos + 1; i <= n; i += i & -i) bitA[b + i] += delta;
}
// 第 k 个活边（k 从 0 起，0 <= k < alive）在其节点数组里的位置
static inline int fwKth(int node, int k) {
    int b = bitB[node], n = cntv[node];
    int idx = 0, kk = k + 1;
    for (int bit = topBit[node]; bit; bit >>= 1) {
        int nx = idx + bit;
        if (nx <= n && bitA[b + nx] < kk) { idx = nx; kk -= bitA[b + idx]; }
    }
    return idx;
}

// 节点数组里 y_at_X >= Y 的活边数；若恰有活边穿过该点则 bd=1。
// 前提：数组在 REFX 处的 y 次序 == 在 X 处的 y 次序（只在「活边互不相交」时成立）。
//   · 全活（无修改动过这个节点）⇒ 整个数组处处有序，直接二分 O(log)
//   · 否则数组里混着已删边的错位项 ⇒ 只能在对「活边子序列」做次序二分 O(log^2)
static inline int countAboveClean(int node, long long X, long long Y, int &bd) {
    int n = cntv[node], o = offv[node];
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (cmpAtY(poolE[o + mid], X, Y) < 0) lo = mid + 1; else hi = mid;
    }
    if (lo < n && cmpAtY(poolE[o + lo], X, Y) == 0) bd = 1;
    return n - lo;
}
static inline int countAboveDirty(int node, long long X, long long Y, int &bd) {
    int o = offv[node], alive = aliveT[node];
    int lo = 0, hi = alive;              // 首个 y_at_X >= Y 的活边，按「活边次序」二分
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        if (cmpAtY(poolE[o + fwKth(node, mid)], X, Y) < 0) lo = mid + 1; else hi = mid;
    }
    if (lo < alive) {
        if (cmpAtY(poolE[o + fwKth(node, lo)], X, Y) == 0) bd = 1;
    }
    return alive - lo;
}

static void queryRec(int node, int l, int r, int k, long long X, long long Y,
                     int &cross, int &bd) {
    if (cntv[node] > 0) {
        if (aliveT[node] == cntv[node]) cross += countAboveClean(node, X, Y, bd);
        else cross += countAboveDirty(node, X, Y, bd);
    }
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (k <= mid) queryRec(node << 1, l, mid, k, X, Y, cross, bd);
    else queryRec(node << 1 | 1, mid + 1, r, k, X, Y, cross, bd);
}

// 0=out 1=in 2=bd
static int locate(long long X, long long Y) {
    int k = (int)(upper_bound(xs, xs + m, (int)X) - xs);
    if (k == 0) return 0; // 所有顶点都在右侧 ⇒ 必在外
    {   // 命中顶点：(X,Y) 恰是某个顶点
        long long key = (long long)(int)X * MOD2 + (long long)(unsigned int)(int)Y;
        int p = (int)(lower_bound(vKey, vKey + nvt, key) - vKey);
        if (p < nvt && vKey[p] == key && vBirth[vId[p]] <= curOp) return 2;
    }
    {   // 竖边（半开区间 k 条件不会收录它们，且排序中 dx=0 会破坏次序）单独判边界
        int lo = (int)(lower_bound(vertX, vertX + vertCnt, (int)X) - vertX);
        for (int i = lo; i < vertCnt && vertX[i] == (int)X; i++) {
            int e = vertId[i];
            if (!ealive[e]) continue;
            int y1 = vy[eu[e]], y2 = vy[ev[e]];
            if (y1 > y2) { int t = y1; y1 = y2; y2 = t; }
            if (Y >= y1 && Y <= y2) return 2;
        }
    }
    int cross = 0, bd = 0;
    queryRec(1, 1, m, k, X, Y, cross, bd);
    if (bd) return 2;
    return (cross & 1) ? 1 : 0;
}

// ------------------------------ 边的激活 / 停用 ------------------------------
static void edgeUpdate(int node, int l, int r, int ql, int qr, int e, int delta) {
    if (ql <= l && r <= qr) {
        REFX = xs[lof[node] - 1];
        int o = offv[node], n = cntv[node];
        int lo = 0, hi = n;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (lessRef(poolE[o + mid], e)) lo = mid + 1; else hi = mid;
        }
        fwAdd(node, lo, delta);
        aliveT[node] += delta;
        return;
    }
    int mid = (l + r) >> 1;
    if (ql <= mid) edgeUpdate(node << 1, l, mid, ql, qr, e, delta);
    if (qr > mid) edgeUpdate(node << 1 | 1, mid + 1, r, ql, qr, e, delta);
}

static void setEdge(int e, int delta) {
    ealive[e] = (delta > 0);
    if (vx[eu[e]] == vx[ev[e]]) return; // 竖边不影响竖直射线的穿越计数
    int a = idxOfV[eu[e]], b = idxOfV[ev[e]];
    if (a > b) { int t = a; a = b; b = t; }
    edgeUpdate(1, 1, m, a + 1, b, e, delta);
}

// ------------------------------ 主体 ------------------------------
struct Op {
    int p;
    long long a[7];
    int cid; // 修改插入的新点
    int e1, e2;
};
static Op ops[50005];

static vector<int> incV[MAXV]; // 每个顶点当前活边（度数恒为 2）

static int newEdge(int u, int v) {
    if (vx[u] > vx[v]) { int t = u; u = v; v = t; }
    eu[ecnt] = u; ev[ecnt] = v;
    return ecnt++;
}

int main() {
    long long t;
    if (!readInt(t)) return 0;
    int N = (int)t;
    for (int i = 0; i < N; i++) {
        long long x, y;
        readInt(x); readInt(y);
        vx[nvt] = (int)x; vy[nvt] = (int)y; vBirth[nvt] = -1; nvt++;
    }
    long long Q;
    if (!readInt(Q)) return 0;
    for (int i = 0; i < Q; i++) {
        long long p;
        readInt(p);
        ops[i].p = (int)p;
        if (p == 0) {
            for (int j = 0; j < 7; j++) readInt(ops[i].a[j]);
            ops[i].cid = ops[i].e1 = ops[i].e2 = -1;
        } else {
            for (int j = 0; j < 6; j++) readInt(ops[i].a[j]);
            // 新点 c
            int cid = nvt;
            vx[nvt] = (int)ops[i].a[4]; vy[nvt] = (int)ops[i].a[5]; vBirth[nvt] = i; nvt++;
            ops[i].cid = cid;
        }
    }

    // 按 x 排序给每个顶点定下标（保留重复的 x：同 x 两端点的边（竖边）k 区间不会
    // 覆盖任何询问点，等价于「射线取 X+ε」，因此无需特殊处理；竖边单独判边界）
    {
        static int ord[MAXV];
        for (int i = 0; i < nvt; i++) ord[i] = i;
        sort(ord, ord + nvt, [](int a, int b) {
            if (vx[a] != vx[b]) return vx[a] < vx[b];
            return a < b;
        });
        for (int i = 0; i < nvt; i++) { idxOfV[ord[i]] = i; xs[i] = vx[ord[i]]; }
        m = nvt;
    }
    // 顶点坐标编码表
    {
        static pair<long long, int> pr[MAXV];
        for (int v = 0; v < nvt; v++) pr[v] = make_pair((long long)vx[v] * MOD2 + (long long)(unsigned int)vy[v], v);
        sort(pr, pr + nvt);
        for (int v = 0; v < nvt; v++) { vKey[v] = pr[v].first; vId[v] = pr[v].second; }
    }

    // 建边（初始 N 条 + 每次修改 2 条），顺序固定
    for (int i = 0; i < N; i++) {
        int j = (i + 1) % N;
        newEdge(i, j);
    }
    for (int i = 0; i < Q; i++) {
        if (ops[i].p == 1) {
            long long *a = ops[i].a;
            long long ka = (long long)a[0] * MOD2 + (long long)(unsigned int)(int)a[1];
            long long kb = (long long)a[2] * MOD2 + (long long)(unsigned int)(int)a[3];
            int ia = (int)(lower_bound(vKey, vKey + nvt, ka) - vKey);
            int ib = (int)(lower_bound(vKey, vKey + nvt, kb) - vKey);
            int A = vId[ia], B = vId[ib], C = ops[i].cid;
            ops[i].e1 = newEdge(A, C);
            ops[i].e2 = newEdge(C, B);
        }
    }

    // 竖边表（按 x 排序，供边界判定）
    for (int e = 0; e < ecnt; e++) {
        if (vx[eu[e]] == vx[ev[e]]) { vertX[vertCnt] = vx[eu[e]]; vertId[vertCnt] = e; vertCnt++; }
    }
    if (vertCnt > 1) {
        // 简单选择：按 x 重排（vertCnt 通常很小）
        for (int i = 1; i < vertCnt; i++) {
            int kx = vertX[i], ki = vertId[i], j = i - 1;
            while (j >= 0 && vertX[j] > kx) { vertX[j + 1] = vertX[j]; vertId[j + 1] = vertId[j]; j--; }
            vertX[j + 1] = kx; vertId[j + 1] = ki;
        }
    }

    buildTree();

    // 初始边激活 + 邻接表
    for (int e = 0; e < N; e++) {
        setEdge(e, 1);
        incV[eu[e]].push_back(e);
        incV[ev[e]].push_back(e);
    }

    char obuf[1 << 20];
    int olen = 0;
    long long x0 = 0, y0 = 0;
    int last = -1; // <0：还没遇到第一问；到第一问时才判 (0,0)（此刻的多边形状态）

    for (int i = 0; i < Q; i++) {
        curOp = i;
        if (ops[i].p == 0) {
            if (last < 0) last = locate(0, 0); // 第一问：把 (0,0) 当作上一次询问
            long long *a = ops[i].a;
            long long r = a[0];
            long long sx, sy;
            if (last == 1) { sx = a[1]; sy = a[2]; }
            else if (last == 2) { sx = a[5]; sy = a[6]; }
            else { sx = a[3]; sy = a[4]; }
            long long X = (r * x0 + sx) % MODC;
            long long Y = (r * y0 + sy) % MODC;
            int ans = locate(X, Y);
            if (ans == 1) { obuf[olen++] = 'i'; obuf[olen++] = 'n'; }
            else if (ans == 2) { obuf[olen++] = 'b'; obuf[olen++] = 'd'; }
            else { obuf[olen++] = 'o'; obuf[olen++] = 'u'; obuf[olen++] = 't'; }
            obuf[olen++] = '\n';
            if (olen > (1 << 19)) { fwrite(obuf, 1, olen, stdout); olen = 0; }
            x0 = X; y0 = Y; last = ans;
        } else {
            long long *a = ops[i].a;
            long long ka = (long long)a[0] * MOD2 + (long long)(unsigned int)(int)a[1];
            long long kb = (long long)a[2] * MOD2 + (long long)(unsigned int)(int)a[3];
            int ia = (int)(lower_bound(vKey, vKey + nvt, ka) - vKey);
            int ib = (int)(lower_bound(vKey, vKey + nvt, kb) - vKey);
            int A = vId[ia], B = vId[ib];
            // 找活边 (A,B)
            int del = -1;
            for (size_t k = 0; k < incV[A].size(); k++) {
                int e = incV[A][k];
                if (ev[e] == B || eu[e] == B) { del = e; break; }
            }
            if (del >= 0) {
                setEdge(del, -1);
                for (size_t k = 0; k < incV[A].size(); k++)
                    if (incV[A][k] == del) { incV[A][k] = incV[A].back(); incV[A].pop_back(); break; }
                for (size_t k = 0; k < incV[B].size(); k++)
                    if (incV[B][k] == del) { incV[B][k] = incV[B].back(); incV[B].pop_back(); break; }
            }
            int e1 = ops[i].e1, e2 = ops[i].e2;
            setEdge(e1, 1); setEdge(e2, 1);
            incV[eu[e1]].push_back(e1); incV[ev[e1]].push_back(e1);
            incV[eu[e2]].push_back(e2); incV[ev[e2]].push_back(e2);
        }
    }
    if (olen) fwrite(obuf, 1, olen, stdout);
    return 0;
}
