#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static const int D = 5;
struct Mat { ll a[D][D]; };
static Mat mul(const Mat &A, const Mat &B) {
    Mat C;
    memset(&C, 0, sizeof(C));
    for (int i = 0; i < D; ++i)
        for (int k = 0; k < D; ++k) if (A.a[i][k])
            for (int j = 0; j < D; ++j)
                C.a[i][j] = (C.a[i][j] + A.a[i][k] * B.a[k][j]) % MOD;
    return C;
}
static Mat pw[32];
static ll pref(ll n) {
    if (n < 0) return 0;
    if (n <= 3) return n == 3 ? 1 : 0;
    ll v[D] = {1, 0, 0, 0, 1}; // a3,a2,a1,a0,S3 at k=3
    ll e = n - 3;
    for (int b = 0; e > 0; ++b, e >>= 1) {
        if (e & 1) {
            ll nv[D];
            for (int j = 0; j < D; ++j) {
                ll s = 0;
                for (int i = 0; i < D; ++i) s = (s + v[i] * pw[b].a[i][j]) % MOD;
                nv[j] = s;
            }
            for (int j = 0; j < D; ++j) v[j] = nv[j];
        }
    }
    return v[4];
}
int main() {
    Mat T;
    memset(&T, 0, sizeof(T));
    // new state = [a(k+1), a(k), a(k-1), a(k-2), S(k+1)]
    for (int j = 0; j < 4; ++j) T.a[j][0] = 1; // sum old a's -> new a
    T.a[0][1] = T.a[1][2] = T.a[2][3] = 1;
    for (int j = 0; j < 4; ++j) T.a[j][4] = 1;
    T.a[4][4] = 1;
    pw[0] = T;
    for (int b = 1; b < 32; ++b) pw[b] = mul(pw[b-1], pw[b-1]);
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        ll m, n;
        scanf("%lld %lld", &m, &n);
        ll ans = (pref(n) - pref(m - 1) + MOD) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
