// P1358 扑克牌：C(n,a1)*C(n-a1,a2)*... mod 10007
// n ≤ 1e4 < 10007（质数）⇒ 直接阶乘 + 逆元即可，不需要 Lucas
#include <cstdio>
typedef long long ll;
static const ll MOD = 10007;
static ll fact[10005], invfact[10005];
static ll pw(ll b, ll e) { b %= MOD; ll r = 1; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
static ll C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fact[n] * invfact[k] % MOD * invfact[n - k] % MOD;
}
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    fact[0] = 1;
    for (int i = 1; i <= n; ++i) fact[i] = fact[i-1] * i % MOD;
    invfact[n] = pw(fact[n], MOD - 2);
    for (int i = n; i >= 1; --i) invfact[i-1] = invfact[i] * i % MOD;
    ll ans = 1; int rem = n;
    for (int i = 0; i < m; ++i) {
        int a; scanf("%d", &a);
        if (a > rem) { ans = 0; }
        if (ans) ans = ans * C(rem, a) % MOD;
        rem -= a; if (rem < 0) rem = 0;
    }
    printf("%lld\n", ans);
    return 0;
}
