#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
struct Mat { ll a[2][2]; };
static Mat mul(const Mat &A, const Mat &B) {
    Mat C;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
            C.a[i][j] = (A.a[i][0] * B.a[0][j] + A.a[i][1] * B.a[1][j]) % MOD;
    return C;
}
static ll f(ll n) {
    if (n == 0) return 1;
    if (n == 1) return 1;
    if (n == 2) return 3;
    Mat base; base.a[0][0] = 3; base.a[0][1] = MOD - 1; base.a[1][0] = 1; base.a[1][1] = 0;
    Mat res; res.a[0][0] = res.a[1][1] = 1; res.a[0][1] = res.a[1][0] = 0;
    ll e = n - 2;
    while (e > 0) {
        if (e & 1) res = mul(res, base);
        base = mul(base, base);
        e >>= 1;
    }
    // [f2,f1]^T -> first component res[0][0]*3 + res[0][1]*1
    return (res.a[0][0] * 3 + res.a[0][1]) % MOD;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        ll n;
        scanf("%lld", &n);
        ll ans = (f(n) - n % MOD + MOD) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
