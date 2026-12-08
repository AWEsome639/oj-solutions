// UOJ #424 【集训队作业2018】count
// 结论：不同构类 <-> n 点二叉树(笛卡尔树)形态，且用满 1..m 可行 <=> (m<=n 且 每条到根的路径上左儿子边数 <= m-1)
//       <=> 半长 n 的 Dyck 路，所有上升段长度 <= m。
// GF：G_H = Q_{H-1}/Q_H, Q_H = Q_{H-1} - x Q_{H-2} (Q_{-1}=1, Q_0=1-x)，答案 = [x^n] G_{m-1}。
// 换元 rho = x(1+rho)^2（即 rho = xC^2），K = m+2：
//   ans = sum_{i>=0} W(Ki+1) - sum_{i>=1} W(Ki-1),  W(j) = j/n * C(2n, n-j)
#include <cstdio>
#include <vector>

typedef long long ll;
static const int MOD = 998244353;

static ll pw(ll b, ll e) {
    ll r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (m > n) { printf("0\n"); return 0; }  // 用满 1..m 至少要 m 个位置
    const int N = 2 * n;
    std::vector<ll> fact(N + 1), inv(N + 1);
    fact[0] = 1;
    for (int i = 1; i <= N; ++i) fact[i] = fact[i - 1] * i % MOD;
    inv[N] = pw(fact[N], MOD - 2);
    for (int i = N; i >= 1; --i) inv[i - 1] = inv[i] * i % MOD;
    const ll invn = pw(n, MOD - 2);
    const ll fn = fact[N];
    // W(j) = j/n * C(2n, n-j),  0 若 j<1 或 j>n
    auto W = [&](ll j) -> ll {
        if (j < 1 || j > n) return 0;
        ll c = fn * inv[n - (int)j] % MOD * inv[n + (int)j] % MOD;
        return j % MOD * invn % MOD * c % MOD;
    };
    const ll K = (ll)m + 2;
    ll ans = 0;
    for (ll i = 0; K * i + 1 <= n; ++i) ans = (ans + W(K * i + 1)) % MOD;
    for (ll i = 1; K * i - 1 <= n; ++i) ans = (ans - W(K * i - 1) + MOD) % MOD;
    printf("%lld\n", ans % MOD);
    return 0;
}
