#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static const ll PHI = MOD - 1;
struct Mat { ll a[2][2]; };
static Mat mul(const Mat &A, const Mat &B) {
    Mat C;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
            C.a[i][j] = (A.a[i][0] * B.a[0][j] + A.a[i][1] * B.a[1][j]) % PHI;
    return C;
}
static ll modpow(ll a, ll e) {
    ll r = 1; a %= MOD;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll f0, f1, n, K;
        scanf("%lld %lld %lld %lld", &f0, &f1, &n, &K);
        if (n == 0) { printf("%lld\n", f0 % MOD); continue; }
        if (n == 1) { printf("%lld\n", f1 % MOD); continue; }
        if (K == 0) { printf("1\n"); continue; }
        if (f0 % MOD == 0 || f1 % MOD == 0) { printf("0\n"); continue; }
        ll km = K % PHI;
        Mat base;
        base.a[0][0] = km; base.a[0][1] = km;
        base.a[1][0] = 1; base.a[1][1] = 0;
        Mat res;
        res.a[0][0] = res.a[1][1] = 1; res.a[0][1] = res.a[1][0] = 0;
        ll e = n - 1;
        while (e > 0) {
            if (e & 1) res = mul(res, base);
            base = mul(base, base);
            e >>= 1;
        }
        // vector [a1,b?] handled separately: a_n = res[0][1], b_n = res[0][0]
        ll expA = res.a[0][1];
        ll expB = res.a[0][0];
        ll ans = modpow(f0, expA) * modpow(f1, expB) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
