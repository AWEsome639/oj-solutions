// UOJ #246  标准 IO（附件只有 ex_routine*.in/out，无 .h/grader，题面无 quiz radio）
// 题意：max over 区间 [l,r], r-l+1>=k  的  s(l,r)*(r-l)，s = 区间内两两差绝对值的最小值。
// 做法：
//   记 f(s) = 满足「区间内任意两元素差 >= s」的最长区间长度。答案 = max_s s*(f(s)-1) 且 f(s)>=k。
//   f 关于 s 单调不增；且 (f(s)-1)*s <= m-1（区间内元素两两 >= s 相距，值域 [1,m]），
//   故 s*(f(s)-1) <= m-1，可用「hi*(f(lo)-1) 与 m-1 取小」做上界剪枝的分治枚举 s。
//   f(s) 用 O(n log m) 求：B[j] = max{ p<j : |a_p-a_j| < s }（值域线段树查区间最大下标），
//   M[r]=max_{q<=r}B[q]，则最长区间结束于 r 时为 r-M[r]，取最大即 f(s)。
#include <cstdio>
#include <algorithm>
#include <vector>

typedef long long ll;

namespace {
int n, m, k;
std::vector<int> a;      // 1-indexed，值 1..m
int P;                   // >= m 的 2 的幂
std::vector<int> seg;    // 值域线段树（叶子=该值上出现过的最大下标）
ll ans;
#ifdef STATS
long long g_evals;
#endif

int rangeMax(int l, int r) {          // [l,r] 闭区间，1<=l<=r<=m
    int res = 0;
    l += P - 1; r += P - 1;
    while (l <= r) {
        if (l & 1) { if (seg[l] > res) res = seg[l]; ++l; }
        if (!(r & 1)) { if (seg[r] > res) res = seg[r]; --r; }
        l >>= 1; r >>= 1;
    }
    return res;
}

void pointUpd(int v, int val) {       // 值 v 处记录下标 val（单调增大）
    int i = v + P - 1;
    if (seg[i] >= val) return;
    seg[i] = val;
    for (i >>= 1; i >= 1; i >>= 1) {
        int nv = seg[i << 1] > seg[i << 1 | 1] ? seg[i << 1] : seg[i << 1 | 1];
        if (seg[i] >= nv) break;
        seg[i] = nv;
    }
}

// 最长区间长度，使区间内任意两元素取值之差 >= s（无此区间则返回 1）
int longestWindow(int s) {
#ifdef STATS
    ++g_evals;
#endif
    std::fill(seg.begin(), seg.end(), 0);
    int pref = 0, best = 0;
    for (int j = 1; j <= n; ++j) {
        int v = a[j];
        int L = v - s + 1; if (L < 1) L = 1;
        int R = v + s - 1; if (R > m) R = m;
        int b = rangeMax(L, R);
        if (b > pref) pref = b;       // pref = M[j]
        int len = j - pref;           // 以 j 结尾的最长合法区间
        if (len > best) best = len;
        pointUpd(v, j);
    }
    return best;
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
    ans = 0;

    // s*(k-1) <= m-1  ⇒  s <= (m-1)/(k-1)
    int hiLim = m - 1;
    if (k - 1 > 0) {
        int q = (m - 1) / (k - 1);
        if (q < hiLim) hiLim = q;
    }
    if (hiLim >= 1) {
        int f1 = longestWindow(1);
        if (f1 >= k) {
            consider(1, f1);
            if (hiLim >= 1) solve(1, hiLim, f1);
        }
    }

    printf("%lld\n", ans);
#ifdef STATS
    fprintf(stderr, "evals=%lld ans=%lld\n", g_evals, ans);
#endif
    return 0;
}
