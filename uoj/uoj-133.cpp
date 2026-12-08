// UOJ #133. 【UR #9】电路手动分析
// 模型：n*m 网格图无三角形，故「复杂程度」= 现存/加线后图的最大团大小 s。
//       要造出 s 团，必须补齐 S 内全部非邻接点对：
//           need(s) = min_{|S|=s} ( C(s,2) - e(S) ) = C(s,2) - maxe(s)
//       e(S) 的界：设 S 占 h 行、w 列，则横向边 <= s-h、纵向边 <= s-w，故
//           e(S) <= 2s - h - w，且 h*w >= s；
//       压缩（每行左对齐 + 行长非增排序）可达等号，条件是 s 在 [h+w-1, h*w] 内，
//       于是 maxe(s) = 2s - t(s)，t(s) = min{ h+w : h<=n, w<=m, h*w>=s, h+w-1<=s }。
//       答案 = max{ s <= n*m : s(s-1)/2 - 2s + t(s) <= r }，g(s) 单调不减 => 二分。
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include <algorithm>

typedef long long ll;
typedef __int128 lll;

// 输入上限（题面保证）：n,m <= 1e9，r <= 1e18
static const ll LIM_NM = 1000000000LL;
static const ll LIM_R  = 1000000000000000000LL;  // 1e18
// g(s) <= r <= 1e18 时 s <= (5+sqrt(9+8r))/2 < 1.42e9，故 2e9 是高界的一个安全上界
static const ll S_HI_CAP = 2000000000LL;

static ll isqrt_ll(ll x) {              // floor(sqrt(x))，精确（先估后用整数修正）
    if (x <= 0) return 0;
    ll r = (ll)std::sqrt((double)x);
    while ((lll)(r + 1) * (r + 1) <= (lll)x) ++r;
    while (r > 0 && (lll)r * r > (lll)x) --r;
    return r;
}

// t(s) = min{h+w : 1<=h<=n, w=ceil(s/h)<=m, h*w>=s, h+w-1<=s}；无可行解返回 -1
// 目标函数 f(h)=h+ceil(s/h) 在 sqrt(s) 附近取极小；可行域是区间 [ceil(s/m), min(n,s)]，
// 故最优解必落在 {sqrt(s) 邻域} ∪ {区间两端} 中，逐个候选枚举即可。
static ll min_hw(ll s, ll n, ll m) {
    if (s < 1) return -1;
    ll L = (s + m - 1) / m;             // ceil(s/m)：w<=m 等价于 h>=L
    ll R = std::min(n, s);
    if (L < 1) L = 1;
    if (R < L) return -1;               // s > n*m 时才会发生
    ll h0 = isqrt_ll(s);
    if (h0 < L) h0 = L;
    if (h0 > R) h0 = R;

    ll best = -1;
    struct Probe {
        static void run(ll h, ll s, ll n, ll m, ll &best) {
            if (h < 1 || h > n || h > s) return;
            ll w = (s + h - 1) / h;
            if (w < 1 || w > m) return;
            if ((lll)h * w < (lll)s) return;         // h*w>=s
            if ((lll)h + w - 1 > (lll)s) return;     // h+w-1<=s（形状可实现）
            ll v = h + w;
            if (best < 0 || v < best) best = v;
        }
    };
    for (ll d = -4; d <= 4; ++d) Probe::run(h0 + d, s, n, m, best);
    Probe::run(L, s, n, m, best);
    Probe::run(L + 1, s, n, m, best);
    Probe::run(L + 2, s, n, m, best);
    Probe::run(R, s, n, m, best);
    Probe::run(R - 1, s, n, m, best);
    Probe::run(1, s, n, m, best);
    Probe::run(n, s, n, m, best);
    Probe::run(s, s, n, m, best);
    return best;
}

// g(s) = C(s,2) - 2s + t(s)，需求的补边数（无可行形状时返回 +inf 哨兵）
static lll need(ll s, ll n, ll m) {
    ll t = min_hw(s, n, m);
    if (t < 0) return (lll)1 << 120;
    lll c = (lll)s * (lll)(s - 1) / 2;
    return c - (lll)2 * (lll)s + (lll)t;
}

int main(void) {
    ll n, m, r;
    if (std::scanf("%lld %lld %lld", &n, &m, &r) != 3) std::abort();
    // 硬约束：不静默截断，越界直接 abort
    if (n < 1 || m < 1 || r < 0) std::abort();
    if (n > LIM_NM || m > LIM_NM || r > LIM_R) std::abort();

    lll Nll = (lll)n * (lll)m;                       // n,m<=1e9 => <=1e18，ll 可容
    if (Nll > (lll)2000000000000000000LL) std::abort();
    ll N = (ll)Nll;
    if (N < 1) std::abort();

    ll hi = std::min<ll>(N, S_HI_CAP);
    if (hi < 1) std::abort();
    // 二分：g 单调不减（s>=2 时 g(s+1)-g(s) = s-2 + Δt >= 0；g(1)=g(2)=0）
    ll lo = 1;
    while (lo < hi) {
        ll mid = lo + (hi - lo + 1) / 2;
        if (need(mid, n, m) <= (lll)r) lo = mid;
        else hi = mid - 1;
    }
    ll ans = lo;

    // 满规模自检（真实输入也执行，代价 O(1)）
    if (ans < 1 || ans > N) std::abort();                    // 越界 0 容忍
    if (need(ans, n, m) > (lll)r) std::abort();              // 答案自身必须可行
    if (ans < N) {
        if (need(ans + 1, n, m) <= (lll)r) std::abort();     // 必须极大
    } else if (hi != N) {
        std::abort();                                        // 满格时必须真的扫到 N
    }
    std::printf("%lld\n", ans);
    return 0;
}
