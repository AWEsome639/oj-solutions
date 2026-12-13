#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<vector<ll>> Mat;

ll MOD;

Mat mul(const Mat& A, const Mat& B, int S) {
    Mat C(S, vector<ll>(S, 0));
    for (int i = 0; i < S; ++i)
        for (int k = 0; k < S; ++k) {
            if (A[i][k] == 0) continue;
            ll aik = A[i][k];
            for (int j = 0; j < S; ++j)
                C[i][j] = (C[i][j] + aik * B[k][j]) % MOD;
        }
    return C;
}

Mat matpow(Mat T, ll e, int S) {
    Mat R(S, vector<ll>(S, 0));
    for (int i = 0; i < S; ++i) R[i][i] = 1;
    while (e > 0) {
        if (e & 1) R = mul(R, T, S);
        T = mul(T, T, S);
        e >>= 1;
    }
    return R;
}

int main() {
    ll n;
    int a, b;
    scanf("%lld%d%d%lld", &n, &a, &b, &MOD);
    int K = a + b + 1;
    int S = 2 * K;
    vector<vector<ll>> C(K, vector<ll>(K, 0));
    for (int i = 0; i < K; ++i) {
        C[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
    }
    Mat T(S, vector<ll>(S, 0));
    for (int t = 0; t < K; ++t) {
        T[t][t] = 1;
        T[t][K + t] = 1;
        for (int k = 0; k <= t; ++k)
            T[K + t][k] = C[t][k];
    }
    Mat R = matpow(T, n, S);
    vector<ll> E(K, 0);
    for (int t = 0; t < K; ++t)
        E[t] = (R[t][0] + R[K + t][0]) % MOD;

    vector<ll> pown(a + 1, 1);
    for (int i = 1; i <= a; ++i) pown[i] = pown[i - 1] * (n % MOD) % MOD;

    ll ans = 0;
    for (int k = 0; k <= a; ++k) {
        ll coef = C[a][k] * pown[a - k] % MOD;
        if (k & 1) coef = (MOD - coef) % MOD;
        ans = (ans + coef * E[k + b]) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O((a+b)^3 log n), Memory: O((a+b)^2)
