// UOJ #836 【NOIP2023】双序列拓展  —— O(n+m) 顺扫 + 前缀不变性跳转
// 判定：答案 = (X[0]>Y[0] ? P(X,Y) : P(Y,X))；两个方向互斥（起点格只能有一个方向成立）
// P(A,B)：n×m 网格 (1,1)→(n,m)，步长 (1,0)/(0,1)/(1,1)，沿途格 A[p]>B[q]
// 行优先贪心：u = 第 i 行可达最右列（可达集为前缀 [1..u]）；
//   cap=min(u+1,m)，q*=≤cap 的最右 j 使 B[j]<A[i]（无则失败），再取 q* 所在连续合法段末端。
#include <cstdio>
#include <climits>
#include <vector>
#include <cstdint>
#include <cstring>

static const int RB = 1 << 16;
static char ibuf[RB];
static int ipos = 0, ilen = 0;
static inline int gc(void) {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, RB, stdin); ipos = 0; if (ilen <= 0) return -1; }
    return (int)(unsigned char)ibuf[ipos++];
}
static inline bool rdint(int &out) {
    int c = gc();
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = (int)(neg ? -v : v);
    return true;
}

struct Seg {
    int sz, nb;
    int *mn, *mx;
    std::vector<int> buf;
    void build(const int *b, int n) {
        nb = n; sz = 1; while (sz < n) sz <<= 1;
        buf.assign((size_t)4 * sz, 0);
        mn = buf.data(); mx = buf.data() + 2 * (size_t)sz;
        for (int i = 0; i < 2 * sz; ++i) { mn[i] = INT_MAX; mx[i] = INT_MIN; }
        for (int i = 0; i < n; ++i) { mn[sz + i] = b[i]; mx[sz + i] = b[i]; }
        for (int i = sz - 1; i >= 1; --i) {
            int a = mn[2 * i], b2 = mn[2 * i + 1];
            mn[i] = a < b2 ? a : b2;
            a = mx[2 * i]; b2 = mx[2 * i + 1];
            mx[i] = a > b2 ? a : b2;
        }
    }
    void upd(int idx, int val) {
        int p = sz + idx;
        mn[p] = val; mx[p] = val;
        for (p >>= 1; p >= 1; p >>= 1) {
            int a = mn[2 * p], b = mn[2 * p + 1];
            mn[p] = a < b ? a : b;
            a = mx[2 * p]; b = mx[2 * p + 1];
            mx[p] = a > b ? a : b;
        }
    }
    // [0,cap] 内最右的 < v 的位置，无则 -1
    int rightmostLess(int cap, int v) const {
        if (cap < 0) return -1;
        if (cap >= sz) cap = sz - 1;
        int L = sz, R = sz + cap;
        int ln[26], lc = 0, rn[26], rc = 0;
        while (L <= R) {
            if (L & 1) ln[lc++] = L++;
            if (!(R & 1)) rn[rc++] = R--;
            L >>= 1; R >>= 1;
        }
        for (int t = 0; t < rc; ++t) {
            int nd = rn[t];
            if (mn[nd] < v) {
                while (nd < sz) { int r2 = nd * 2 + 1; nd = (mn[r2] < v) ? r2 : nd * 2; }
                return nd - sz;
            }
        }
        for (int t = lc - 1; t >= 0; --t) {
            int nd = ln[t];
            if (mn[nd] < v) {
                while (nd < sz) { int r2 = nd * 2 + 1; nd = (mn[r2] < v) ? r2 : nd * 2; }
                return nd - sz;
            }
        }
        return -1;
    }
    // [from,nb-1] 内最左的 >= v 的位置，无则 -1
    int firstGeq(int from, int v) const {
        if (from >= nb) return -1;
        if (from < 0) from = 0;
        int L = sz + from, R = sz + sz - 1;
        int ln[26], lc = 0, rn[26], rc = 0;
        while (L <= R) {
            if (L & 1) ln[lc++] = L++;
            if (!(R & 1)) rn[rc++] = R--;
            L >>= 1; R >>= 1;
        }
        for (int t = 0; t < lc; ++t) {
            int nd = ln[t];
            if (mx[nd] >= v) {
                while (nd < sz) { int l2 = nd * 2; nd = (mx[l2] >= v) ? l2 : l2 + 1; }
                int p = nd - sz;
                return p < nb ? p : -1;
            }
        }
        for (int t = rc - 1; t >= 0; --t) {
            int nd = rn[t];
            if (mx[nd] >= v) {
                while (nd < sz) { int l2 = nd * 2; nd = (mx[l2] >= v) ? l2 : l2 + 1; }
                int p = nd - sz;
                return p < nb ? p : -1;
            }
        }
        return -1;
    }
    int rangeMin(int l, int r) const {
        if (l > r) return INT_MAX;
        int res = INT_MAX;
        int L = sz + l, R = sz + r;
        while (L <= R) {
            if (L & 1) { if (mn[L] < res) res = mn[L]; ++L; }
            if (!(R & 1)) { if (mn[R] < res) res = mn[R]; --R; }
            L >>= 1; R >>= 1;
        }
        return res;
    }
};

static int N, M, Q;
static std::vector<int> X, Y;
static Seg segX, segY;
static std::vector<int> trajXY, trajYX;
static int failXY = -1, failYX = -1;
static bool okXY = false, okYX = false;

// 基准轨迹（不修改的数组），顺扫一次
static void baseSim(const int *A, int na, const Seg &colSeg, const int *B, int nb,
                    std::vector<int> &traj, int &failRow, bool &ok) {
    for (int i = 0; i < na; ++i) traj[(size_t)i] = -1;
    failRow = -1; ok = false;
    if (A[0] <= B[0]) { failRow = 0; return; }
    int t = colSeg.firstGeq(0, A[0]);
    int u = (t < 0) ? nb - 1 : t - 1;
    traj[0] = u;
    for (int p = 1; p < na; ++p) {
        int cap = u + 1; if (cap > nb - 1) cap = nb - 1;
        int qs = (B[cap] < A[p]) ? cap : colSeg.rightmostLess(cap, A[p]);
        if (qs < 0) { failRow = p; return; }
        int r = colSeg.firstGeq(qs, A[p]);
        u = (r < 0) ? nb - 1 : r - 1;
        traj[(size_t)p] = u;
    }
    ok = (u >= nb - 1);
}

// 每问的转移缓存（(cap,v) -> u），清空代价 = 一次 memset
static const int KWALK = 10;
static const int CW = 17, CSZ = 1 << CW, CMASK = CSZ - 1;
static uint64_t ckey[CSZ];
static int cval[CSZ];
static int lastCap = -1, lastV = -1, lastU = -2;

// 一次判定；baseUsable: 列数组本问未改动 ⇒ 可用基准轨迹跳转
static bool solveQ(const int *A, int na, const Seg &colSeg, const int *B, int nb,
                   const Seg &rowSeg, const std::vector<int> &traj, int baseFail,
                   bool baseOk, bool baseUsable, int firstModRow, int lastModRow) {
    if (A[0] <= B[0]) return false;
    if (A[na - 1] <= B[nb - 1]) return false;
    if (rowSeg.mx[1] <= colSeg.mx[1]) return false;
    if (rowSeg.mn[1] <= colSeg.mn[1]) return false;

    int u, p;
    if (baseUsable && firstModRow > 0) {
        if (baseFail >= 0 && baseFail < firstModRow) return false;
        u = traj[(size_t)(firstModRow - 1)];
        if (u < 0) return false;
        p = firstModRow;
    } else {
        const int t = colSeg.firstGeq(0, A[0]);
        u = (t < 0) ? nb - 1 : t - 1;
        p = 1;
        if (u >= nb - 1 && rowSeg.rangeMin(1, na - 1) > B[nb - 1]) return true;
    }
    const int lastB = B[nb - 1];
    for (; p < na; ++p) {
        if (baseUsable && p > lastModRow && u == traj[(size_t)(p - 1)]) return baseOk;
        int cap = u + 1; if (cap > nb - 1) cap = nb - 1;
        const int v = A[p];
        int u2;
        if (cap == lastCap && v == lastV) {
            u2 = lastU;
        } else {
            const uint64_t key = ((((uint64_t)(uint32_t)cap) << 32) | (uint32_t)v) + 1u;
            const uint32_t h = (uint32_t)((key * 0x9E3779B97F4A7C15ull) >> 40) & CMASK;
            if (ckey[h] == key) {
                u2 = cval[h];
            } else {
                // ① 先在常数预算内朴素左走，走不动再落到线段树
                int qs;
                if (B[cap] < v) qs = cap;
                else {
                    int q = cap - 1, st = 0;
                    while (q >= 0 && B[q] >= v) { --q; if (++st >= KWALK) { q = -2; break; } }
                    if (q == -2) qs = colSeg.rightmostLess(cap, v);
                    else qs = q;   // q<0 表示没有合法列 ⇒ -1
                }
                if (qs >= 0) {
                    int r = qs + 1, st = 0;
                    while (r < nb && B[r] < v) { ++r; if (++st >= KWALK) { r = -1; break; } }
                    if (r < 0) {
                        const int rr = colSeg.firstGeq(qs, v);
                        u2 = (rr < 0) ? nb - 1 : rr - 1;
                    } else u2 = (r >= nb) ? nb - 1 : r - 1;
                } else u2 = -1;
                ckey[h] = key; cval[h] = u2;
            }
            lastCap = cap; lastV = v; lastU = u2;
        }
        if (u2 < 0) return false;
        u = u2;
        if (u >= nb - 1 && rowSeg.rangeMin(p + 1, na - 1) > lastB) return true;
    }
    return u >= nb - 1;
}

int main(void) {
    int c = 0;
    if (!rdint(c)) return 0;
    if (!rdint(N)) return 0;
    rdint(M); rdint(Q);
    X.resize((size_t)N); Y.resize((size_t)M);
    for (int i = 0; i < N; ++i) rdint(X[(size_t)i]);
    for (int i = 0; i < M; ++i) rdint(Y[(size_t)i]);

    segX.build(X.data(), N);
    segY.build(Y.data(), M);
    trajXY.assign((size_t)N, -1);
    trajYX.assign((size_t)M, -1);
    baseSim(X.data(), N, segY, Y.data(), M, trajXY, failXY, okXY);
    baseSim(Y.data(), M, segX, X.data(), N, trajYX, failYX, okYX);

    char *out = new char[(size_t)Q + 2];
    int oi = 0;
    {
        bool a = false;
        if (X[0] > Y[0]) a = okXY;
        else if (Y[0] > X[0]) a = okYX;
        out[oi++] = a ? '1' : '0';
    }

    std::vector<int> px, vx, ox, py, vy, oy;
    for (int qi = 0; qi < Q; ++qi) {
        int kx = 0, ky = 0;
        if (!rdint(kx)) break;
        rdint(ky);
        px.clear(); vx.clear(); ox.clear();
        py.clear(); vy.clear(); oy.clear();
        int firstModX = INT_MAX, lastModX = -1, firstModY = INT_MAX, lastModY = -1;
        for (int j = 0; j < kx; ++j) {
            int p = 0, v = 0; rdint(p); rdint(v); --p;
            ox.push_back(X[(size_t)p]); px.push_back(p); vx.push_back(v);
            X[(size_t)p] = v; segX.upd(p, v);
            if (p < firstModX) firstModX = p;
            if (p > lastModX) lastModX = p;
        }
        for (int j = 0; j < ky; ++j) {
            int p = 0, v = 0; rdint(p); rdint(v); --p;
            oy.push_back(Y[(size_t)p]); py.push_back(p); vy.push_back(v);
            Y[(size_t)p] = v; segY.upd(p, v);
            if (p < firstModY) firstModY = p;
            if (p > lastModY) lastModY = p;
        }
        bool ans;
        if (kx == 0 && ky == 0) {
            ans = (X[0] > Y[0]) ? okXY : ((Y[0] > X[0]) ? okYX : false);
        } else if (X[0] == Y[0]) ans = false;
        else if (X[0] > Y[0]) {
            memset(ckey, 0, sizeof(ckey));
            lastCap = -1; lastV = -1; lastU = -2;
            ans = solveQ(X.data(), N, segY, Y.data(), M, segX, trajXY, failXY, okXY,
                         ky == 0, firstModX, lastModX);
        } else {
            memset(ckey, 0, sizeof(ckey));
            lastCap = -1; lastV = -1; lastU = -2;
            ans = solveQ(Y.data(), M, segX, X.data(), N, segY, trajYX, failYX, okYX,
                         kx == 0, firstModY, lastModY);
        }
        out[oi++] = ans ? '1' : '0';
        for (size_t j = 0; j < px.size(); ++j) { X[(size_t)px[j]] = ox[j]; segX.upd(px[j], ox[j]); }
        for (size_t j = 0; j < py.size(); ++j) { Y[(size_t)py[j]] = oy[j]; segY.upd(py[j], oy[j]); }
    }
    out[oi] = '\0';
    fwrite(out, 1, (size_t)oi, stdout);
    fputc('\n', stdout);
    delete[] out;
    return 0;
}
