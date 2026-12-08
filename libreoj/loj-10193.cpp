// LOJ 10193 「一本通 6.1 例 1」序列的第 k 个数
// 等差：a+(k-1)d；等比：a*q^(k-1)。全程对 200907 取模。
#include <cstdio>
typedef long long ll;
static const ll MOD = 200907;

static ll pw(ll b, ll e) {
    ll r = 1 % MOD;
    b %= MOD;
    if (b < 0) b += MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll a, b, c, k;
        if (scanf("%lld %lld %lld %lld", &a, &b, &c, &k) != 4) break;
        ll ans;
        if (b - a == c - b) {                    // 等差
            ll d = ((b - a) % MOD + MOD) % MOD;
            ans = ((a % MOD) + ((k - 1) % MOD) * d % MOD) % MOD;
        } else {                                 // 等比，q=b/a 为整数
            ll q = b / a;
            ans = (a % MOD) * pw(q, k - 1) % MOD;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
