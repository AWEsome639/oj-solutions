// UOJ #187 【UR #13】Ernd
// 标准 IO。n 个水果，第 i 个在时刻 b_i 出现在坐标 a_i（b 单调递增）。
// 盘子在 0 时刻可放在任意整数坐标，每单位时间可左/右/不动。
// 接到形成若干极长连续段，得分为各段长度平方和。求最大得分。
//
// 建模：接到 i 后再接到 j 需 |a_j - a_i| <= b_j - b_i
//        <=> (a_i-b_i) >= (a_j-b_j) 且 (a_i+b_i) <= (a_j+b_j)
//        令 u_i = a_i-b_i, v_i = a_i+b_i，即 u 不增、v 不减。
// 被接集合的极长连续段 = 极长下标连续段；段 [l..i] 可用当且仅当区间内相邻都满足
// u 不增 / v 不减。记 L[i] = 该条件给 i 的最左可延伸起点。
// dp[i] = max_{l in [L[i],i]} ( F[l] + (i-l+1)^2 )
// F[l] = max(0, max{ dp[p] : p<l, u_p>=u_l, v_p<=v_l })   —— 二维偏序取 max
//
// 两个转移：
//  (1) F[l]：对时间做 CDQ，左半按 u 降序、BIT 按 v 前缀取 max。
//  (2) (i-l+1)^2 项：令 x=i+1, q=l，则 (i+1-q)^2 = x^2 - 2qx + q^2，
//      每个 l 是一条斜率 -2l、截距 F[l]+l^2 的直线，查询 x 处的最大值。
//      窗口 l in [L[i], i] 两端都单调 ⇒ CDQ 里左半贡献给右半时
//      也是一个后缀窗口，按 l 递减插入（斜率单调增）+ 凸包二分查询。
// 复杂度 O(n log^2 n)。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
#include <string>

typedef long long ll;

static const int MAXN = 500005;
static const ll NEG = -(ll)4e18;

int n;
ll A[MAXN], B[MAXN];
ll U[MAXN], V[MAXN];
int Lid[MAXN];          // 最左可延伸起点（0-based）
int vrank_[MAXN];       // v 的离散化秩（1-based）
ll dp[MAXN], Fv[MAXN], bestv[MAXN];
int ordg[MAXN], tmpg[MAXN];

// ---- v 离散化 ----
static ll vsort[MAXN];
int vn;

// ---- BIT：v 前缀 max，带时间戳免清空 ----
ll bitVal[MAXN];
int bitTime[MAXN];
int curTime;

inline void bitUpd(int i, ll val, int t) {
    for (; i <= vn; i += i & -i) {
        if (bitTime[i] != t) { bitTime[i] = t; bitVal[i] = val; }
        else if (bitVal[i] < val) bitVal[i] = val;
    }
}
inline ll bitQry(int i, int t) {
    ll r = NEG;
    for (; i > 0; i -= i & -i) {
        if (bitTime[i] == t && bitVal[i] > r) r = bitVal[i];
    }
    return r;
}

// ---- 凸包（斜率单调增）----
ll hs[MAXN], hb[MAXN];
int hp;

inline void hullAdd(ll s, ll b) {
    while (hp >= 2) {
        ll sA = hs[hp - 2], bA = hb[hp - 2];
        ll sB = hs[hp - 1], bB = hb[hp - 1];
        // B 冗余 <=> (bB-bA)*(sB-sC) >= (bC-bB)*(sA-sB)
        if ((bB - bA) * (sB - s) >= (b - bB) * (sA - sB)) --hp;
        else break;
    }
    hs[hp] = s; hb[hp] = b; ++hp;
}
inline ll hullQry(ll x) {
    int lo = 0, hi = hp - 1;
    while (lo < hi) {
        int mid = (lo + hi) >> 1;
        ll f1 = hs[mid] * x + hb[mid];
        ll f2 = hs[mid + 1] * x + hb[mid + 1];
        if (f1 <= f2) lo = mid + 1; else hi = mid;
    }
    return hs[lo] * x + hb[lo];
}

static void cdq(int lo, int hi) {
    if (lo == hi) {
        // F[lo] 已收齐所有 p<lo 的贡献；bestv[lo] 已收齐所有 l in [L[lo],lo-1] 的贡献
        ll c1 = Fv[lo] + 1;                      // 单点成段：[lo,lo] 长度 1
        ll c2 = NEG;
        if (bestv[lo] > NEG / 2) {
            ll x = (ll)lo + 1;
            c2 = x * x + bestv[lo];
        }
        dp[lo] = (c1 > c2) ? c1 : c2;
        return;
    }
    int mid = (lo + hi) >> 1;
    // 把 ordg[lo..hi]（按 u 降序）按左右半拆开，保持各自有序
    if (lo != hi) {
        int p = lo, q = mid + 1;
        for (int k = lo; k <= hi; ++k) {
            int id = ordg[k];
            if (id <= mid) tmpg[p++] = id; else tmpg[q++] = id;
        }
        for (int k = lo; k <= hi; ++k) ordg[k] = tmpg[k];
    }

    cdq(lo, mid);

    // (1) 二维偏序：左半 p -> 右半 i，要求 u_p >= u_i 且 v_p <= v_i
    {
        ++curTime;
        int t = curTime;
        int i = lo;
        for (int k = mid + 1; k <= hi; ++k) {
            int qi = ordg[k];
            while (i <= mid && U[ordg[i]] >= U[qi]) {
                int id = ordg[i];
                bitUpd(vrank_[id], dp[id], t);
                ++i;
            }
            ll m = bitQry(vrank_[qi], t);
            if (m > Fv[qi]) Fv[qi] = m;
        }
    }

    // (2) 长度平方项：左半 l -> 右半 i，l in [max(lo,L[i]), mid]
    {
        hp = 0;
        int ptr = mid;
        for (int i = hi; i >= mid + 1; --i) {
            int need = (Lid[i] > lo) ? Lid[i] : lo;
            while (ptr >= need) {
                hullAdd(-2LL * ptr, Fv[ptr] + (ll)ptr * ptr);
                --ptr;
            }
            if (hp > 0) {
                ll cand = hullQry((ll)i + 1);
                if (cand > bestv[i]) bestv[i] = cand;
            }
        }
    }

    cdq(mid + 1, hi);

    // 归并还原按 u 降序，供上层交叉步使用
    {
        int p = lo, q = mid + 1, w = lo;
        while (p <= mid && q <= hi) {
            if (U[ordg[p]] >= U[ordg[q]]) tmpg[w++] = ordg[p++];
            else tmpg[w++] = ordg[q++];
        }
        while (p <= mid) tmpg[w++] = ordg[p++];
        while (q <= hi) tmpg[w++] = ordg[q++];
        for (int k = lo; k <= hi; ++k) ordg[k] = tmpg[k];
    }
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        if (scanf("%lld %lld", &A[i], &B[i]) != 2) return 0;
        U[i] = A[i] - B[i];
        V[i] = A[i] + B[i];
        vsort[i] = V[i];
    }
    // L[i]：最后一次相邻不合法（u 增 或 v 减）的位置 +1
    {
        int lastbad = -1;
        for (int i = 0; i < n; ++i) {
            if (i > 0 && (U[i] > U[i - 1] || V[i] < V[i - 1])) lastbad = i - 1;
            Lid[i] = lastbad + 1;
        }
    }
    // 离散化 v
    std::sort(vsort, vsort + n);
    vn = (int)(std::unique(vsort, vsort + n) - vsort);
    for (int i = 0; i < n; ++i)
        vrank_[i] = (int)(std::lower_bound(vsort, vsort + vn, V[i]) - vsort) + 1;

    // 初值
    for (int i = 0; i < n; ++i) { Fv[i] = 0; bestv[i] = NEG; dp[i] = NEG; }
    curTime = 0;

    // ordg 按 u 降序
    {
        std::vector<std::pair<ll, int> > t(n);
        for (int i = 0; i < n; ++i) t[i] = std::make_pair(-U[i], i);
        std::sort(t.begin(), t.end());
        for (int i = 0; i < n; ++i) ordg[i] = t[i].second;
    }

    if (n > 0) cdq(0, n - 1);

    ll ans = 0;
    for (int i = 0; i < n; ++i) if (dp[i] > ans) ans = dp[i];
    printf("%lld\n", ans);
    return 0;
}
