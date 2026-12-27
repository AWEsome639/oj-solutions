#include <bits/stdc++.h>
using namespace std;

// Modulo
const int MOD = 1000000007;

// Matrix size
const int N = 5;

// Matrix type
typedef array<array<long long, N>, N> mat;

// Multiply two matrices
mat mul(const mat &a, const mat &b) {
    mat res = {};
    for (int i = 0; i < N; ++i)
        for (int k = 0; k < N; ++k)
            for (int j = 0; j < N; ++j)
                res[i][j] = (res[i][j] + a[i][k] * b[k][j]) % MOD;
    return res;
}

// Matrix exponentiation
mat powmat(mat base, long long exp) {
    mat res = {};
    for (int i = 0; i < N; ++i) res[i][i] = 1;
    while (exp) {
        if (exp & 1) res = mul(res, base);
        base = mul(base, base);
        exp >>= 1;
    }
    return res;
}

// Compute S(x): sum_{i=0}^x a_i
long long S(long long x) {
    if (x <= 2) return 0;
    // Base vector at n=3: [a_3, a_2, a_1, a_0, S_3] = [1,0,0,0,1]
    array<long long, N> base = {1, 0, 0, 0, 1};
    // Transition matrix T
    mat T = {{
        {1,1,1,1,0},
        {1,0,0,0,0},
        {0,1,0,0,0},
        {0,0,1,0,0},
        {1,1,1,1,1}
    }};
    mat Tpow = powmat(T, x - 3);
    long long res = 0;
    for (int i = 0; i < N; ++i)
        res = (res + Tpow[4][i] * base[i]) % MOD;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        long long m, n;
        cin >> m >> n;
        long long ans = (S(n) - S(m - 1)) % MOD;
        if (ans < 0) ans += MOD;
        cout << ans << '\n';
    }
    return 0;
}
