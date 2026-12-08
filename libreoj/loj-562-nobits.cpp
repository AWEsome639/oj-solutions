// LOJ-562 「LibreOJ Round #9」Tangjz 的背包
// f(v) = 从 {1..n} 中选 m 个不同数、和为 v 的方案数；令 N = n - m。
// 写 a_i = i + b_i (0 <= b_1 <= ... <= b_m <= N)，则 sum = sum(b_i) + m(m+1)/2，
// p = mN + m(m+1)/2，于是 答案 = BASE^{mN} * sum_{多重集} q^{sum b_i}  (q = BASE^{-1})
//       = BASE^{mN} * h_m(1, q, ..., q^N) = BASE^{mN} * [N+m choose m]_q = BASE^{mN} * [n choose m]_q
// 求高斯二项式：[a choose b]_q = P[a]/(P[b]P[a-b])，P[t] = prod_{j<=t}(1-q^j)（a < ord(q) 时无零因子）。
// q 的阶 d | p-1，用 q-Lucas 定理（d 是 q 的阶，数值已验证）：
//   [A choose B]_q = C(floor(A/d), floor(B/d)) * [A mod d choose B mod d]_q
// 复杂度：预处理 O(d + maxA')，询问 O(1) + 一次快速幂。
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;
static const ll BASE = 19190506;

ll pw(ll a, ll b) { ll r = 1; a %= MOD; while (b) { if (b & 1) r = r * a % MOD; a = a * a % MOD; b >>= 1; } return r; }

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<ll> ns(T), ms(T);
    ll maxA2 = 0;
    for (int i = 0; i < T; i++) {
        scanf("%lld %lld", &ns[i], &ms[i]);
        // 先占位，d 稍后确定
    }

    // q = BASE^{-1} 的阶（p-1 = 2^23 * 7 * 17）
    ll d = MOD - 1;
    for (ll f : {2LL, 7LL, 17LL})
        while (d % f == 0 && pw(BASE, d / f) == 1) d /= f;

    ll q = pw(BASE, MOD - 2);

    // P[t] = prod_{j=1..t} (1 - q^j)，t = 0..d-1
    vector<int> P(d), invP(d), qp(d);
    qp[0] = 1;
    for (ll i = 1; i < d; i++) qp[i] = (int)((ll)qp[i - 1] * q % MOD);
    P[0] = 1;
    for (ll i = 1; i < d; i++) {
        int f = (1 - qp[i] + MOD) % MOD;
        P[i] = (int)((ll)P[i - 1] * f % MOD);
    }
    invP[d - 1] = (int)pw(P[d - 1], MOD - 2);
    for (ll i = d - 1; i >= 1; i--) {
        int f = (1 - qp[i] + MOD) % MOD;
        invP[i - 1] = (int)((ll)invP[i] * f % MOD);
    }

    for (int i = 0; i < T; i++) maxA2 = max(maxA2, ns[i] / d + 1);
    int LIM = (int)maxA2 + 2;
    vector<int> fact(LIM), invfact(LIM);
    fact[0] = 1;
    for (int i = 1; i < LIM; i++) fact[i] = (int)((ll)fact[i - 1] * i % MOD);
    invfact[LIM - 1] = (int)pw(fact[LIM - 1], MOD - 2);
    for (int i = LIM - 1; i >= 1; i--) invfact[i - 1] = (int)((ll)invfact[i] * i % MOD);
    auto C = [&](ll a, ll b) -> ll {
        if (b < 0 || b > a) return 0;
        if (a >= LIM) return 0;   // 超出预处理（本数据不会发生：a <= n/d < 1.1e6）
        return (ll)fact[a] * invfact[b] % MOD * invfact[a - b] % MOD;
    };

    for (int i = 0; i < T; i++) {
        ll n = ns[i], m = ms[i];
        if (m < 0 || m > n) { printf("0\n"); continue; }
        ll A = n, B = m;
        ll a2 = A / d, b2 = B / d, a1 = A % d, b1 = B % d;
        ll small;
        if (b1 > a1) small = 0;
        else small = (ll)P[a1] * invP[b1] % MOD * invP[a1 - b1] % MOD;
        ll gauss = small * C(a2, b2) % MOD;
        ll e = (ll)((__int128)(m % (MOD - 1)) * ((n - m) % (MOD - 1)) % (MOD - 1));
        ll ans = gauss * pw(BASE, e) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
