#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Mat {
    ll a[4][4];
    Mat() { memset(a, 0, sizeof(a)); }
};

Mat mul(const Mat& A, const Mat& B, ll mod) {
    Mat C;
    for (int i = 0; i < 4; ++i) {
        for (int k = 0; k < 4; ++k) {
            if (A.a[i][k] == 0) continue;
            ll aik = A.a[i][k];
            for (int j = 0; j < 4; ++j) {
                C.a[i][j] = (C.a[i][j] + aik * B.a[k][j]) % mod;
            }
        }
    }
    return C;
}

Mat matpow(Mat base, ll exp, ll mod) {
    Mat res;
    for (int i = 0; i < 4; ++i) res.a[i][i] = 1;
    while (exp > 0) {
        if (exp & 1) res = mul(res, base, mod);
        base = mul(base, base, mod);
        exp >>= 1;
    }
    return res;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        ll a2, N, m;
        scanf("%lld %lld %lld", &a2, &N, &m);
        if (N == 1) {
            printf("%lld\n", 1 % m);
            continue;
        }
        ll c = (2 * a2) % m;
        // build matrix M
        Mat M;
        ll c2 = (c * c) % m;
        ll neg2c = (m - (2 * c) % m) % m;
        M.a[0][0] = c2;
        M.a[0][1] = neg2c;
        M.a[0][2] = 1;
        M.a[0][3] = 0;
        M.a[1][0] = c;
        M.a[1][1] = (m - 1) % m;
        M.a[1][2] = 0;
        M.a[1][3] = 0;
        M.a[2][0] = 1;
        M.a[2][1] = 0;
        M.a[2][2] = 0;
        M.a[2][3] = 0;
        M.a[3][0] = c2;
        M.a[3][1] = neg2c;
        M.a[3][2] = 1;
        M.a[3][3] = 1;

        // initial v2
        ll a2sq = (a2 % m) * (a2 % m) % m;
        ll v[4];
        v[0] = a2sq;
        v[1] = (a2 % m) * (1 % m) % m;
        v[2] = 1 % m;
        v[3] = (1 + a2sq) % m;

        ll exp = N - 2;
        Mat P = matpow(M, exp, m);

        // compute P * v
        ll ans[4] = {0,0,0,0};
        for (int i = 0; i < 4; ++i) {
            ll sum = 0;
            for (int j = 0; j < 4; ++j) {
                sum = (sum + P.a[i][j] * v[j]) % m;
            }
            ans[i] = sum;
        }
        printf("%lld\n", ans[3]);
    }
    return 0;
}
