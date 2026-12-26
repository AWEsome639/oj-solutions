#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll MOD = 1000000000LL;

struct Mat {
    int k;
    ll a[10][10];
    Mat(int kk = 0, bool ident = false) : k(kk) {
        memset(a, 0, sizeof(a));
        if (ident) for (int i = 0; i < k; i++) a[i][i] = 1;
    }
};
static Mat mul(const Mat& A, const Mat& B) {
    int k = A.k;
    Mat C(k);
    for (int i = 0; i < k; i++)
        for (int j = 0; j < k; j++) {
            ll s = 0;
            for (int t = 0; t < k; t++) {
                s = (s + (A.a[i][t] * B.a[t][j]) % MOD) % MOD;
            }
            C.a[i][j] = s;
        }
    return C;
}
static Mat matPow(Mat base, ll e) {
    Mat res(base.k, true);
    while (e > 0) {
        if (e & 1) res = mul(res, base);
        base = mul(base, base);
        e >>= 1;
    }
    return res;
}

int main() {
    int C;
    if (scanf("%d", &C) != 1) return 0;
    while (C--) {
        int k;
        scanf("%d", &k);
        vector<ll> b(k), c(k);
        for (int i = 0; i < k; i++) { scanf("%lld", &b[i]); b[i] %= MOD; }
        for (int i = 0; i < k; i++) { scanf("%lld", &c[i]); c[i] %= MOD; }
        ll n;
        scanf("%lld", &n);
        if (n <= k) {
            printf("%lld\n", b[n - 1] % MOD);
            continue;
        }
        Mat M(k);
        for (int j = 0; j < k; j++) M.a[0][j] = c[j];
        for (int i = 1; i < k; i++) M.a[i][i - 1] = 1;
        Mat P = matPow(M, n - k);
        ll ans = 0;
        for (int j = 0; j < k; j++) {
            ans = (ans + P.a[0][j] * b[k - 1 - j]) % MOD;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
