// UOJ #285 数据分块鸡
// 模型：总代价 = Σ_询问 Σ_块 g(块, 询问)，g 为题目给出的分块代价；对切点做 DP。
// 本实现：dp[x] = min_{y<x} dp[y] + W(y,x)，W 用差分数组对固定 x 一次扫描求出 O(q+x)，
//         总复杂度 O(n*q + n^2)。支持 n <= 3000（子任务 1、2），超出则 abort（不静默截断）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

typedef long long ll;
static const ll INF = (ll)4e18;

int main() {
    int n = 0, q = 0;
    if (scanf("%d %d", &n, &q) != 2) { fprintf(stderr, "bad input header\n"); return 1; }
    const int LIM_N = 3000;
    if (n < 2) { fprintf(stderr, "n < 2\n"); abort(); }
    if (n > LIM_N) {
        fprintf(stderr, "ABORT: n=%d exceeds supported %d for this implementation\n", n, LIM_N);
        abort();
    }
    if (q < 0) { fprintf(stderr, "q < 0\n"); abort(); }
    std::vector<int> L(q), R(q);
    for (int i = 0; i < q; i++) {
        if (scanf("%d %d", &L[i], &R[i]) != 2) { fprintf(stderr, "bad query %d\n", i); abort(); }
        if (!(1 <= L[i] && L[i] < R[i] && R[i] <= n)) {
            fprintf(stderr, "bad query %d: %d %d\n", i, L[i], R[i]);
            abort();
        }
    }
    if (q == 0) { printf("0\n"); return 0; }

    std::vector<ll> dp(n + 1, INF), dc(n + 2, 0), ds(n + 2, 0);
    dp[1] = 0;

    for (int x = 2; x <= n; x++) {
        // 清空差分数组：只清 [1, x] 这一片有效区间
        for (int i = 1; i <= x + 1; i++) { dc[i] = 0; ds[i] = 0; }
        // 区间 [a,b] (y 坐标) 加常数/斜率，自动裁剪到 [1, x-1]
        int hi = x - 1;
        auto addc = [&](int a, int b, ll v) {
            if (a < 1) a = 1;
            if (b > hi) b = hi;
            if (a > b) return;
            dc[a] += v; dc[b + 1] -= v;
        };
        auto adds = [&](int a, int b, ll v) {
            if (a < 1) a = 1;
            if (b > hi) b = hi;
            if (a > b) return;
            ds[a] += v; ds[b + 1] -= v;
        };
        for (int i = 0; i < q; i++) {
            const int l = L[i], r = R[i];
            // (1) 块完全被询问包含: y >= l 且 x <= r  ->  g = 1,  y in [l, x-1]
            if (r >= x) addc(l, hi, 1);
            // (2) 块包含询问: y <= l 且 x >= r  ->  g = (l-y)+(x-r) = (l+x-r) - y
            //     r <  x: y in [1, l] 全用线性式（y=l 时给 x-r >= 1，正确）
            //     r == x: y=l 是恰好相等，由 (1) 给 1；故线性式只覆盖 [1, l-1]
            if (r < x) { addc(1, l, (ll)(l + x - r)); adds(1, l, -1); }
            else if (r == x) { addc(1, l - 1, (ll)(l + x - r)); adds(1, l - 1, -1); }
            // (3) 部分重叠-左: y < l < x < r  ->  g = min(x-l, l-y)，D = x-l > 0
            if (r > x && l < x) {
                int D = x - l;
                addc(1, l - D, (ll)D);                          // l-y >= D  -> g = D
                addc(l - D + 1, l - 1, (ll)l);                  // l-y <  D  -> g = l-y
                adds(l - D + 1, l - 1, -1);
            }
            // (4) 部分重叠-右: l < y < r < x  ->  g = min(r-y, x-r)，E = x-r > 0
            if (r < x) {
                int E = x - r;
                addc(l + 1, std::min(r - 1, r - E), (ll)E);              // r-y >= E -> g = E
                addc(std::max(l + 1, r - E + 1), r - 1, (ll)r);          // r-y <  E -> g = r-y
                adds(std::max(l + 1, r - E + 1), r - 1, -1);
            }
        }
        ll c = 0, s = 0, best = INF;
        for (int y = 1; y <= hi; y++) {
            c += dc[y]; s += ds[y];
            if (dp[y] >= INF) continue;
            ll w = c + s * (ll)y;
            ll v = dp[y] + w;
            if (v < best) best = v;
        }
        dp[x] = best;
        if (best >= INF) { fprintf(stderr, "infeasible at x=%d\n", x); abort(); }
    }
    printf("%lld\n", dp[n]);
    return 0;
}
