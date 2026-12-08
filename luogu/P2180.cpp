// luogu P2180 摆石子：把石子排成"完整 a 行 × b 列"块 + 一条不满的行，枚举行数取最优
#include <cstdio>
#include <algorithm>

typedef long long ll;

static inline ll c2(ll x) { return x < 2 ? 0LL : x * (x - 1) / 2; }

// N 行、M 列、K 个石子
static ll solve(ll N, ll M, ll K) {
    ll ans = 0;
    ll imax = std::min(N, K);
    for (ll i = 1; i <= imax; ++i) {
        ll j = K / i;                 // 每行尽量多放
        if (j > M) j = M;             // 一行最多 M 个
        if (j < 1) continue;
        ll used = i * j;
        ll cur = c2(i) * c2(j);
        ll rem = K - used;
        if (rem > 0 && i < N) {       // 余下的石子再堆一条不满的行
            ll t = std::min(rem, j);
            cur += i * c2(t);
        }
        if (cur > ans) ans = cur;
    }
    return ans;
}

int main() {
    long long n, m, k;
    if (scanf("%lld %lld %lld", &n, &m, &k) != 3) return 0;
    ll ans = std::max(solve(n, m, k), solve(m, n, k)); // 行列对称各枚举一遍
    printf("%lld\n", ans);
    return 0;
}
