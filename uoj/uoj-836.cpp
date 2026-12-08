// UOJ #836 【NOIP2023】双序列拓展
// 传统题（非交互、无 checker）：输出一行 0/1 串
// 判定：要求 (f_i-g_i)(f_j-g_j)>0 对所有 i,j, 即所有差值同号且非零
//   ⇒ 答案 = path(X,Y) || path(Y,X)
//   path(A,B): 网格行=A 列=B, 从 (1,1) 到 (n,m), 步长 (1,0)/(0,1)/(1,1),
//              所经格子须 A[p] > B[q]  —— 对应把 A、B 各自"拉伸"成同长序列且逐位大于
// 贪心：u = 当前行可达的最右列；第 i 行从 cap=min(u+1,m) 找"最后一个 B[j]<A[i] 的 j"，
//       再向右延伸到该 j 所在连续合法段的末端。
#include <cstdio>
#include <climits>
#include <vector>

static const int READBUF = 1 << 16;
static char ibuf[READBUF];
static int ipos = 0, ilen = 0;
static inline int gc(void) {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, READBUF, stdin); ipos = 0; if (ilen <= 0) return -1; }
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

// 线段树（静态区间 + 单点改）：维护 min / max
//   rightmostLess(cap,v): [0,cap] 中最右的 < v 的位置, 无则 -1
//   leftmostGeq(from,v) : [from,nb-1] 中最左的 >= v 的位置, 无则 -1
struct Seg {
    int sz, nb;
    std::vector<int> mn, mx;
    void build(const int *b, int n) {
        nb = n; sz = 1; while (sz < n) sz <<= 1;
        mn.assign((size_t)2 * sz, INT_MAX);
        mx.assign((size_t)2 * sz, INT_MIN);
        for (int i = 0; i < n; ++i) { mn[sz + i] = b[i]; mx[sz + i] = b[i]; }
        for (int i = sz - 1; i >= 1; --i) {
            mn[i] = mn[2 * i] < mn[2 * i + 1] ? mn[2 * i] : mn[2 * i + 1];
            mx[i] = mx[2 * i] > mx[2 * i + 1] ? mx[2 * i] : mx[2 * i + 1];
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
    static int descRight(const std::vector<int> &mnv, int s, int node, int v) {
        while (node < s) { int rc = node * 2 + 1; node = (mnv[rc] < v) ? rc : node * 2; }
        return node - s;
    }
    static int descLeft(const std::vector<int> &mxv, int s, int node, int v) {
        while (node < s) { int lc = node * 2; node = (mxv[lc] >= v) ? lc : lc + 1; }
        return node - s;
    }
    int rightmostLess(int cap, int v) const {
        if (cap < 0) return -1;
        if (cap >= sz) cap = sz - 1;
        int L = sz, R = sz + cap;
        int lnodes[34], lc = 0, rnodes[34], rc = 0;
        while (L <= R) {
            if (L & 1) lnodes[lc++] = L++;
            if (!(R & 1)) rnodes[rc++] = R--;
            L >>= 1; R >>= 1;
        }
        for (int t = 0; t < rc; ++t) { int nd = rnodes[t]; if (mn[nd] < v) return descRight(mn, sz, nd, v); }
        for (int t = lc - 1; t >= 0; --t) { int nd = lnodes[t]; if (mn[nd] < v) return descRight(mn, sz, nd, v); }
        return -1;
    }
    int rangeMin(int l, int r) const {          // [l,r] 最小值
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
    int leftmostGeq(int from, int v) const {
        if (from >= nb) return -1;
        if (from < 0) from = 0;
        int L = sz + from, R = sz + sz - 1;
        int lnodes[34], lc = 0, rnodes[34], rc = 0;
        while (L <= R) {
            if (L & 1) lnodes[lc++] = L++;
            if (!(R & 1)) rnodes[rc++] = R--;
            L >>= 1; R >>= 1;
        }
        for (int t = 0; t < lc; ++t) {
            int nd = lnodes[t];
            if (mx[nd] >= v) { int p = descLeft(mx, sz, nd, v); if (p < nb) return p; }
        }
        for (int t = rc - 1; t >= 0; --t) {
            int nd = rnodes[t];
            if (mx[nd] >= v) { int p = descLeft(mx, sz, nd, v); if (p < nb) return p; }
        }
        return -1;
    }
};

static int N, M, Q;
static std::vector<int> X, Y;
static Seg segY, segX;
static std::vector<int> baseU, baseV;   // 基准轨迹（未命中处为 -1）
static bool baseOkXY = false, baseOkYX = false;

// 完整跑一遍贪心，把每行状态写入 traj
static bool solveFull(const int *A, int na, const Seg &seg, const int *B, int nb, int *traj) {
    for (int i = 0; i < na; ++i) traj[i] = -1;
    if (A[0] <= B[0]) return false;
    int t = seg.leftmostGeq(0, A[0]);
    int u = (t < 0) ? nb - 1 : t - 1;
    traj[0] = u;
    for (int i = 1; i < na; ++i) {
        int cap = u + 1; if (cap > nb - 1) cap = nb - 1;
        int s = seg.rightmostLess(cap, A[i]);
        if (s < 0) return false;
        int tt = seg.leftmostGeq(s, A[i]);
        u = (tt < 0) ? nb - 1 : tt - 1;
        traj[i] = u;
    }
    return u >= nb - 1;
}

// 带"追上基准轨迹即跳转"的贪心
static bool solveFast(const int *A, int na, const Seg &seg, const int *B, int nb,
                      const int *traj, int lastRowMod, bool colMod, bool baseOk,
                      const Seg &rowSeg) {
    // 必要条件（便宜，先筛掉大部分 0）
    if (A[0] <= B[0]) return false;
    if (A[na - 1] <= B[nb - 1]) return false;
    if (rowSeg.mx[1] <= seg.mx[1]) return false;   // max A > max B
    if (rowSeg.mn[1] <= seg.mn[1]) return false;   // min A > min B
    int t = seg.leftmostGeq(0, A[0]);
    int u = (t < 0) ? nb - 1 : t - 1;
    for (int i = 1; i < na; ++i) {
        if (!colMod && i > lastRowMod && traj[i - 1] == u) return baseOk;
        if (u >= nb - 1 && rowSeg.rangeMin(i, na - 1) > B[nb - 1]) return true; // 已到最后列且后续全可驻留
        int cap = u + 1; if (cap > nb - 1) cap = nb - 1;
        int s = seg.rightmostLess(cap, A[i]);
        if (s < 0) return false;
        int tt = seg.leftmostGeq(s, A[i]);
        u = (tt < 0) ? nb - 1 : tt - 1;
    }
    return u >= nb - 1;
}

int main(void) {
    int c = 0;
    if (!rdint(c)) return 0;
    if (!rdint(N)) return 0;
    rdint(M); rdint(Q);
    X.resize((size_t)N); Y.resize((size_t)M);
    for (int i = 0; i < N; ++i) rdint(X[i]);
    for (int i = 0; i < M; ++i) rdint(Y[i]);

    segX.build(X.data(), N);
    segY.build(Y.data(), M);
    baseU.resize((size_t)N); baseV.resize((size_t)M);
    baseOkXY = solveFull(X.data(), N, segY, Y.data(), M, baseU.data());
    baseOkYX = solveFull(Y.data(), M, segX, X.data(), N, baseV.data());

    char *out = new char[(size_t)Q + 2];
    int oi = 0;
    out[oi++] = (baseOkXY || baseOkYX) ? '1' : '0';

    std::vector<int> px, vx, ox, py, vy, oy;
    for (int qi = 0; qi < Q; ++qi) {
        int kx = 0, ky = 0;
        if (!rdint(kx)) break;
        rdint(ky);
        px.clear(); vx.clear(); ox.clear();
        py.clear(); vy.clear(); oy.clear();
        int lastXMod = -1, lastYMod = -1;
        for (int j = 0; j < kx; ++j) {
            int p = 0, v = 0; rdint(p); rdint(v);
            --p; ox.push_back(X[(size_t)p]); px.push_back(p); vx.push_back(v);
            X[(size_t)p] = v; segX.upd(p, v);
            if (p > lastXMod) lastXMod = p;
        }
        for (int j = 0; j < ky; ++j) {
            int p = 0, v = 0; rdint(p); rdint(v);
            --p; oy.push_back(Y[(size_t)p]); py.push_back(p); vy.push_back(v);
            Y[(size_t)p] = v; segY.upd(p, v);
            if (p > lastYMod) lastYMod = p;
        }
        bool ok = solveFast(X.data(), N, segY, Y.data(), M, baseU.data(), lastXMod, ky > 0, baseOkXY, segX);
        if (!ok) ok = solveFast(Y.data(), M, segX, X.data(), N, baseV.data(), lastYMod, kx > 0, baseOkYX, segY);
        out[oi++] = ok ? '1' : '0';
        for (size_t j = 0; j < px.size(); ++j) { X[(size_t)px[j]] = ox[j]; segX.upd(px[j], ox[j]); }
        for (size_t j = 0; j < py.size(); ++j) { Y[(size_t)py[j]] = oy[j]; segY.upd(py[j], oy[j]); }
    }
    out[oi] = '\0';
    fwrite(out, 1, (size_t)oi, stdout);
    fputc('\n', stdout);
    delete[] out;
    return 0;
}
