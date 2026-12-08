// UOJ #1030 【NOIP2025】糖果店
// 标准 I/O，非交互、非 SPJ（官方附件仅含 candy1..7 的 .in/.ans 样例，无 grader）
//
// 做法：
//   第 i 种糖果买 k 颗的花费：
//     k = 2t   -> t*(x_i+y_i)
//     k = 2t+1 -> t*(x_i+y_i) + x_i
//   "对子"与"单个"完全可分离 => 给定总数 T 与其中 c 个"单颗"，
//     minCost(T,c) = ((T-c)/2)*S + (最小的 c 个 x 之和)，S = min(x_i+y_i)
//   约束：c 与 T 同奇偶，0 <= c <= min(n,T)。
//   对 c 求最小：把 x 升序，c 每 +2 的边际增量 x[p+2j]+x[p+2j+1]-S 单调不降
//   => 凸，二分出第一个 > 0 的位置即最优。外层二分答案 T（每颗糖 >=1 元，故 T <= m）。
#include <cstdio>
#include <algorithm>
#include <vector>

typedef long long ll;
typedef __int128 i128;

int main() {
    int n;
    ll m;
    if (scanf("%d %lld", &n, &m) != 2) return 0;

    std::vector<ll> xs;
    xs.reserve((size_t)n);
    ll S = (ll)4e18;  // min(x_i + y_i)
    for (int i = 0; i < n; ++i) {
        ll x, y;
        if (scanf("%lld %lld", &x, &y) != 2) return 0;
        xs.push_back(x);
        if (x + y < S) S = x + y;
    }
    std::sort(xs.begin(), xs.end());

    std::vector<ll> px((size_t)n + 1, 0);
    for (int i = 0; i < n; ++i) px[(size_t)i + 1] = px[(size_t)i] + xs[(size_t)i];

    // 恰好 T 颗的最小花费
    auto cost = [&](ll T) -> i128 {
        if (T <= 0) return 0;
        i128 best = -1;
        for (int p = 0; p <= 1; ++p) {
            if (((T - (ll)p) & 1LL) != 0) continue;      // 需 c ≡ T (mod 2)
            ll lim = std::min<ll>((ll)n, T);             // c <= min(n, T)
            if ((ll)p > lim) continue;
            ll J = (lim - (ll)p) / 2;                    // c = p + 2j, j in [0, J]
            ll j0 = -1;                                  // 首个 diff>0 的 j
            ll lo = 0, hi = J - 1;
            while (lo <= hi) {
                ll mid = lo + (hi - lo) / 2;
                ll idx = (ll)p + 2 * mid;
                ll d = xs[(size_t)idx] + xs[(size_t)idx + 1] - S;
                if (d > 0) { j0 = mid; hi = mid - 1; }
                else lo = mid + 1;
            }
            ll c = (ll)p + 2 * ((j0 < 0) ? J : j0);
            i128 v = (i128)px[(size_t)c] + (i128)((T - c) / 2) * (i128)S;
            if (best < 0 || v < best) best = v;
        }
        return best < 0 ? (i128)0 : best;
    };

    ll lo = 0, hi = m;          // T <= m，因为每颗糖至少 1 元
    ll ans = 0;
    while (lo <= hi) {
        ll mid = lo + (hi - lo) / 2;
        if (cost(mid) <= (i128)m) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    printf("%lld\n", ans);
    return 0;
}
