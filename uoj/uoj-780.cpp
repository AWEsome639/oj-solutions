// UOJ #780 / NOIP2022 比赛  （传统题：stdin->stdout，答案 mod 2^64）
//
// F(l,r) = sum_{l<=p<=q<=r} max_a(p,q)*max_b(p,q)
// 离线按 r 递增：X[p]=max a[p..r], Y[p]=max b[p..r], Z=X*Y,
//   U[p] = sum_{q=p..r} Z_q[p]，则 F(l,r) = sum_{p=l..r} U[p]。
// 用 U[p] = P[p] + r*Z[p] 维护：第 r 步（k=r-1）Z 由 z0 变 z1 时 P += k*(z0-z1)。
// 把该增量写成对叶子的线性型 P += α*Z + γ*Y + δ*X + ε 并附带 X:=vx / Y:=vy，
// 该标记族对复合封闭 —— 得到 O(log n) 的区间赋值 + 区间求和。
// X/Y 的赋值右端点由单调栈给出（摊还 O(n) 次），总复杂度 O((n+Q) log n)，无对拍。
#include <cstdio>
#include <vector>
#include <utility>

typedef unsigned long long u64;

static const int MAXN = 250005;

static int n;
static u64 sP[4 * MAXN], sZ[4 * MAXN], sX[4 * MAXN], sY[4 * MAXN];
static u64 tA[4 * MAXN], tG[4 * MAXN], tD[4 * MAXN], tE[4 * MAXN], tVX[4 * MAXN], tVY[4 * MAXN];
static char tFX[4 * MAXN], tFY[4 * MAXN];

// 标记 (a,g,d,e ; X:=vx? ; Y:=vy?) 作用于节点 x（区间长 len）
static inline void applyTag(int x, int len, u64 a, u64 g, u64 d, u64 e,
                            bool fx, u64 vx, bool fy, u64 vy) {
    u64 L = (u64)len;
    sP[x] += a * sZ[x] + g * sY[x] + d * sX[x] + e * L;
    u64 nSX = fx ? vx * L : sX[x];
    u64 nSY = fy ? vy * L : sY[x];
    u64 nSZ = (fx && fy) ? vx * vy * L : (fx ? vx * sY[x] : (fy ? vy * sX[x] : sZ[x]));
    sX[x] = nSX; sY[x] = nSY; sZ[x] = nSZ;

    if (!tFX[x] && !tFY[x]) {
        tA[x] = a; tG[x] = g; tD[x] = d; tE[x] = e;
        tFX[x] = (char)(fx ? 1 : 0); tVX[x] = vx;
        tFY[x] = (char)(fy ? 1 : 0); tVY[x] = vy;
        return;
    }
    bool afx = tFX[x] != 0, afy = tFY[x] != 0;
    u64 nA = tA[x], nG = tG[x], nD = tD[x], nE = tE[x];
    if (afx && afy)      nE += a * tVX[x] * tVY[x];
    else if (afx)        nG += a * tVX[x];
    else if (afy)        nD += a * tVY[x];
    else                 nA += a;
    if (afy) nE += g * tVY[x]; else nG += g;
    if (afx) nE += d * tVX[x]; else nD += d;
    nE += e;
    tA[x] = nA; tG[x] = nG; tD[x] = nD; tE[x] = nE;
    tFX[x] = (char)((fx || afx) ? 1 : 0); if (fx) tVX[x] = vx;
    tFY[x] = (char)((fy || afy) ? 1 : 0); if (fy) tVY[x] = vy;
}

static void push(int x, int l, int r) {
    if (!tFX[x] && !tFY[x]) return;
    if (l == r) { tFX[x] = tFY[x] = 0; return; }
    int m = (l + r) >> 1;
    applyTag(x << 1, m - l + 1, tA[x], tG[x], tD[x], tE[x], tFX[x] != 0, tVX[x], tFY[x] != 0, tVY[x]);
    applyTag(x << 1 | 1, r - m, tA[x], tG[x], tD[x], tE[x], tFX[x] != 0, tVX[x], tFY[x] != 0, tVY[x]);
    tFX[x] = tFY[x] = 0;
}

static inline void pull(int x) {
    sP[x] = sP[x << 1] + sP[x << 1 | 1];
    sZ[x] = sZ[x << 1] + sZ[x << 1 | 1];
    sX[x] = sX[x << 1] + sX[x << 1 | 1];
    sY[x] = sY[x << 1] + sY[x << 1 | 1];
}

static void updX(int x, int l, int r, int ql, int qr, u64 v, u64 k) {
    if (ql <= l && r <= qr) { applyTag(x, r - l + 1, k, 0ULL - k * v, 0, 0, true, v, false, 0); return; }
    push(x, l, r);
    int m = (l + r) >> 1;
    if (ql <= m) updX(x << 1, l, m, ql, qr, v, k);
    if (qr > m) updX(x << 1 | 1, m + 1, r, ql, qr, v, k);
    pull(x);
}

static void updY(int x, int l, int r, int ql, int qr, u64 v, u64 k) {
    if (ql <= l && r <= qr) { applyTag(x, r - l + 1, k, 0, 0ULL - k * v, 0, false, 0, true, v); return; }
    push(x, l, r);
    int m = (l + r) >> 1;
    if (ql <= m) updY(x << 1, l, m, ql, qr, v, k);
    if (qr > m) updY(x << 1 | 1, m + 1, r, ql, qr, v, k);
    pull(x);
}

static void qry(int x, int l, int r, int ql, int qr, u64 &sumP, u64 &sumZ) {
    if (ql <= l && r <= qr) { sumP += sP[x]; sumZ += sZ[x]; return; }
    push(x, l, r);
    int m = (l + r) >> 1;
    if (ql <= m) qry(x << 1, l, m, ql, qr, sumP, sumZ);
    if (qr > m) qry(x << 1 | 1, m + 1, r, ql, qr, sumP, sumZ);
}

static int a[MAXN], b[MAXN];
static int qHead[MAXN], qNext[MAXN], qL[MAXN];
static u64 qAns[MAXN];

int main() {
    int T, Q;
    if (scanf("%d %d", &T, &n) != 2) return 0;
    for (int i = 1; i <= n; ++i) if (scanf("%d", &a[i]) != 1) return 0;
    for (int i = 1; i <= n; ++i) if (scanf("%d", &b[i]) != 1) return 0;
    if (scanf("%d", &Q) != 1) return 0;
    for (int i = 1; i <= Q; ++i) {
        int l, r;
        if (scanf("%d %d", &l, &r) != 2) return 0;
        qL[i] = l;
        qNext[i] = qHead[r];
        qHead[r] = i;
    }

    std::vector<std::pair<int, int> > stA, stB;
    stA.reserve((size_t)n + 2);
    stB.reserve((size_t)n + 2);

    for (int r = 1; r <= n; ++r) {
        u64 k = (u64)(r - 1);
        int tA = r;
        while (!stA.empty() && stA.back().second < a[r]) { tA = stA.back().first; stA.pop_back(); }
        stA.push_back(std::make_pair(tA, a[r]));
        updX(1, 1, n, tA, r, (u64)a[r], k);

        int tB = r;
        while (!stB.empty() && stB.back().second < b[r]) { tB = stB.back().first; stB.pop_back(); }
        stB.push_back(std::make_pair(tB, b[r]));
        updY(1, 1, n, tB, r, (u64)b[r], k);

        for (int qi = qHead[r]; qi; qi = qNext[qi]) {
            u64 sumP = 0, sumZ = 0;
            qry(1, 1, n, qL[qi], r, sumP, sumZ);
            qAns[qi] = sumP + (u64)r * sumZ;
        }
    }

    for (int i = 1; i <= Q; ++i) printf("%llu\n", qAns[i]);
    return 0;
}
