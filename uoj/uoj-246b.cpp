// UOJ #246  标准 IO（附件只有 ex_routine*.in/out，无 .h/grader，题面无 quiz radio）
// 题意：max over 区间 [l,r], r-l+1>=k  的  s(l,r)*(r-l)，s = 区间内两两差绝对值的最小值。
// 做法（与 uoj-246.cpp 同一套正确性框架，只换 f(s) 的求值内核 + 加下界）：
//   记 f(s) = 「区间内任意两元素差 >= s」的最长区间长度。答案 = max_s s*(f(s)-1) (f(s)>=k)。
//   f 单调不增；s*(f(s)-1) <= m-1 与 s <= (m-1)/(k-1) 收窄，分治枚举 s。
//   ★ 本次核心改动：f(s) 单次求值从「唯一 O(n log m) 值域线段树」改成三条通道按 s 自适应，
//     三条都**精确**求 f(s)（互为等价实现），按预估代价挑最便宜的一条：
//       A 值域扫描   O(n*2s)   —— 小 s：last[] 上连续区间求 max（4 路展开，顺序访存）
//       B 窗口上限扫描 O(n*cap) —— 大 s：区间长度上界 cap=(m-1)/s+1 很小，只回看 cap 个位置
//       C 值域线段树  O(n log m) —— 中段兜底（与 uoj-246.cpp 内核逐字相同）
//   另加「几何阶梯」先建立下界 ans，让分治的 ub 剪枝更早生效（只增候选，不影响正确性）。
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>

typedef long long ll;

namespace {
int n, m, k;
std::vector<int> a;      // 1-indexed，值 1..m
std::vector<int> lastv;  // 值域上「最后一次出现的下标」，1-indexed
std::vector<int> seg;    // 值域线段树（叶子=该值上出现过的最大下标）
int P;                   // >= m 的 2 的幂
ll ans;

#ifdef STATS
long long g_evals, g_value, g_cap, g_seg, g_cyc;
#endif

// 值 v 处记录下标 val（单调增大）
inline void pointUpd(int v, int val) {
    int i = v + P - 1;
    if (seg[i] >= val) return;
    seg[i] = val;
    for (i >>= 1; i >= 1; i >>= 1) {
        int l = seg[i << 1], r = seg[i << 1 | 1];
        int nv = l > r ? l : r;
        if (seg[i] >= nv) break;
        seg[i] = nv;
    }
}

inline int rangeMax(int l, int r) {   // [l,r] 闭区间，1<=l<=r<=m
    int res = 0;
    l += P - 1; r += P - 1;
    while (l <= r) {
        if (l & 1) { if (seg[l] > res) res = seg[l]; ++l; }
        if (!(r & 1)) { if (seg[r] > res) res = seg[r]; --r; }
        l >>= 1; r >>= 1;
    }
    return res;
}

// ---------------- A：值域扫描（小 s 专用，O(n*(2s-1)) 顺序访存） ----------------
// b_j = max{ p<j : |a_p-a_j| < s }，即值域区间 (a_j-s, a_j+s) 上的 max(last[]).
int fValue(int s) {
#ifdef STATS
    ++g_value;
#endif
    memset(lastv.data(), 0, sizeof(int) * (size_t)(m + 1));
    int* lp = lastv.data();
    const int* ap = a.data();
    int pref = 0, best = 0;
    for (int j = 1; j <= n; ++j) {
        int v = ap[j];
        int L = v - s + 1; if (L < 1) L = 1;
        int R = v + s - 1; if (R > m) R = m;
        int b = 0, t = L;
        for (; t + 3 <= R; t += 4) {          // 4 路展开的区间 max
            int w0 = lp[t], w1 = lp[t + 1], w2 = lp[t + 2], w3 = lp[t + 3];
            int u0 = w0 > w1 ? w0 : w1;
            int u1 = w2 > w3 ? w2 : w3;
            int u = u0 > u1 ? u0 : u1;
            if (u > b) b = u;
        }
        for (; t <= R; ++t) { int w = lp[t]; if (w > b) b = w; }
        if (b > pref) pref = b;
        int len = j - pref;
        if (len > best) best = len;
        lp[v] = j;                            // 先查后更新，保证 p<j
    }
    return best;
}

// ---------------- B：窗口上限扫描（大 s 专用，O(n*cap)） ----------------
// s 给定时任一合法区间长度 <= cap = (m-1)/s+1，故只需回看 cap 个位置；
// 回看窗口内找不到冲突就置 b = lo-1（对本 cap 内的窗口等价于「无冲突」），最后把结果截到 cap。
int fCap(int s, int cap) {
#ifdef STATS
    ++g_cap;
#endif
    const int* ap = a.data();
    int pref = 0, best = 0;
    for (int j = 1; j <= n; ++j) {
        int x = ap[j];
        int lo = j - cap; if (lo < 1) lo = 1;
        int b = lo - 1;
        for (int p = j - 1; p >= lo; --p) {
            int d = ap[p] - x; if (d < 0) d = -d;
            if (d < s) { b = p; break; }      // 从后往前第一个命中即最大 p
        }
        if (b > pref) pref = b;
        int len = j - pref;
        if (len > best) best = len;
    }
    if (best > cap) best = cap;               // F(s) <= cap
    return best;
}

// ---------------- C：值域线段树（中段兜底，与 uoj-246.cpp 逐字相同） ----------------
int fSeg(int s) {
#ifdef STATS
    ++g_seg;
#endif
    std::fill(seg.begin(), seg.end(), 0);
    int pref = 0, best = 0;
    for (int j = 1; j <= n; ++j) {
        int v = a[j];
        int L = v - s + 1; if (L < 1) L = 1;
        int R = v + s - 1; if (R > m) R = m;
        int b = rangeMax(L, R);
        if (b > pref) pref = b;
        int len = j - pref;
        if (len > best) best = len;
        pointUpd(v, j);
    }
    return best;
}

// 按预估代价选通道；三条都精确，故选择不影响答案
int longestWindow(int s) {
#ifdef STATS
    ++g_evals;
#endif
    int cap = (m - 1) / s + 1; if (cap > n) cap = n;
    long long estV = 2LL * s;                 // 每元素 ~2s/4 次顺序取数
    long long estC = 3LL * cap / 2 + 2;       // 每元素 ~1.5*min(cap,期望回看步数)
    long long estS = 360;                     // 值域线段树：每元素约 360 cycle 的随机访存
    if (estV <= estC && estV <= estS) return fValue(s);
    if (estC <= estS) return fCap(s, cap);
    return fSeg(s);
}

inline void consider(int s, int len) {
    if (len >= k) {
        ll cand = (ll)s * (ll)(len - 1);
        if (cand > ans) ans = cand;
    }
}

void solve(int lo, int hi, int fLo) {
    if (fLo < k) return;
    ll ub1 = (ll)hi * (ll)(fLo - 1);
    ll ub2 = (ll)m - 1;
    ll ub = ub1 < ub2 ? ub1 : ub2;
    if (ub <= ans) return;
    consider(lo, fLo);
    if (lo == hi) return;
    int mid = lo + (hi - lo) / 2;
    if (mid == lo) { consider(hi, longestWindow(hi)); return; }
    int fMid = longestWindow(mid);
    consider(mid, fMid);
    solve(lo, mid, fLo);
    if (fMid >= k) solve(mid, hi, fMid);
}
} // namespace

int main() {
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 1;
    a.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        if (scanf("%d", &a[i]) != 1) return 1;
    }
    P = 1;
    while (P < m) P <<= 1;
    seg.assign((size_t)P * 2, 0);
    lastv.assign((size_t)m + 1, 0);
    ans = 0;

    // s*(k-1) <= m-1  ⇒  s <= (m-1)/(k-1)
    int hiLim = m - 1;
    if (k - 1 > 0) {
        int q = (m - 1) / (k - 1);
        if (q < hiLim) hiLim = q;
    }
    if (hiLim >= 1) {
        // 几何阶梯：先用便宜的 s 建立下界（大 s 的 cap 很小、s=1 的 2s 很小，代价都低）
        for (int s = 1; s <= hiLim; ) {
            int f = longestWindow(s);
            if (f < k) break;                 // f 单调不增，再大只会更小
            consider(s, f);
            if (ans >= (ll)m - 1) break;      // (F(s)-1)*s <= m-1，已达上界即最优
            if (s > hiLim / 2) break;
            s <<= 1;
        }
        if (ans < (ll)m - 1) {
            int f1 = longestWindow(1);
            if (f1 >= k) {
                consider(1, f1);
                solve(1, hiLim, f1);
            }
        }
    }

    printf("%lld\n", ans);
#ifdef STATS
    fprintf(stderr, "evals=%lld (value=%lld cap=%lld seg=%lld) ans=%lld\n",
            g_evals, g_value, g_cap, g_seg, ans);
#endif
    return 0;
}
