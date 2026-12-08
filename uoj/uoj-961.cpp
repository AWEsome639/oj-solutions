// UOJ #961 【UR #30】赛场设计
//
// 结论：条件「不存在 a,b,c 使 a 到不了 b、b 到不了 c、c 到不了 a」
//   <=> 任意 3 元子集至少有两对可比
//   <=> 每个点最多与一个点不可比，且不可比关系构成一个匹配
//   <=> 偏序（可达性的传递闭包）等于：若干「块」的线性链，每块是单点或无序对；
//       块内互不可比，块间所有元素可比且方向一致。
// 对固定的块序列 B1<B2<...<Bm：
//   * 块内不能有边；块间边只能从前块指向后块；相邻两块之间的所有边必须存在
//     （相邻块之间没有中间块，可达性只能靠直达边）。
//   * 其余边（跨越两块以上）可以任意出现，不影响闭包，也不会成环。
//   => 方案数 2^{E - sum|Bi||B_{i+1}|},  E = (n^2 - sum|Bi|^2)/2 = C(n,2) - k
//      （k = 对块个数）。总答案 = 2^{C(n,2)} * sum_{块序列} q^{k + sum|Bi||B_{i+1}|}, q = 1/2 mod P。
//
// 逐块从左往右 DP：状态 = 已放置个数 i 与最后一块的大小 s∈{1,2}，
// 转移乘 C(剩余, 块大小) 与相邻权重 q^{s*t}（t 为新块大小），t=2 再乘 q（对块因子）。
// 复杂度 O(n)。
#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;

static ll P;

static inline ll mulmod(ll a, ll b) { return a * b % P; }

static ll powmod(ll a, ll e) {
    ll r = 1 % P;
    a %= P;
    while (e > 0) {
        if (e & 1) r = mulmod(r, a);
        a = mulmod(a, a);
        e >>= 1;
    }
    return r;
}

int main() {
    int n;
    if (scanf("%d %lld", &n, &P) != 2) return 0;
    if (n <= 0) { puts("0"); return 0; }

    const ll q = (P + 1) / 2;              // 1/2 mod P (P 为奇素数)
    const ll q2 = mulmod(q, q);            // 1/4
    const ll q3 = mulmod(q2, q);           // 1/8
    const ll q5 = mulmod(q3, q2);          // 1/32

    // dp1[i], dp2[i]：处理完前 i 个点、最后一块大小为 1 / 2 的加权和
    vector<ll> dp1(n + 2, 0), dp2(n + 2, 0);
    dp1[1] = n % P;                        // 第一块是单点：选法 n
    if (n >= 2) {                          // 第一块是对：选法 C(n,2) 且带因子 q
        ll c = (ll)n * (n - 1) / 2 % P;
        dp2[2] = mulmod(c, q);
    }
    for (int i = 1; i <= n; i++) {
        int rem = n - i;
        if (rem <= 0) break;
        ll c2 = (rem >= 2) ? ((ll)rem * (rem - 1) / 2 % P) : 0;
        if (dp1[i]) {
            dp1[i + 1] = (dp1[i + 1] + mulmod(mulmod(dp1[i], q), (ll)rem % P)) % P;
            if (rem >= 2)
                dp2[i + 2] = (dp2[i + 2] + mulmod(mulmod(dp1[i], q3), c2)) % P;
        }
        if (dp2[i]) {
            dp1[i + 1] = (dp1[i + 1] + mulmod(mulmod(dp2[i], q2), (ll)rem % P)) % P;
            if (rem >= 2)
                dp2[i + 2] = (dp2[i + 2] + mulmod(mulmod(dp2[i], q5), c2)) % P;
        }
    }

    ll tot = (dp1[n] + dp2[n]) % P;
    ll e = ((ll)n * (n - 1) / 2) % (P - 1);   // 费马小定理降幂
    ll ans = mulmod(tot, powmod(2, e));
    printf("%lld\n", ans);
    return 0;
}
