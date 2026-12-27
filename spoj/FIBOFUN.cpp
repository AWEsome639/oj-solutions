#include <bits/stdc++.h>
using namespace std;

// 3x3 matrix, mod M
typedef long long ll;
typedef vector<vector<ll>> mat;

// Multiply two 3x3 matrices mod M
mat mul(const mat &A, const mat &B, ll M) {
    mat C(3, vector<ll>(3, 0));
    for (int i = 0; i < 3; ++i)
        for (int k = 0; k < 3; ++k)
            for (int j = 0; j < 3; ++j)
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % M;
    return C;
}

// Matrix exponentiation: A^p mod M
mat powmat(mat A, ll p, ll M) {
    mat res = {{1,0,0},{0,1,0},{0,0,1}};
    while (p) {
        if (p & 1) res = mul(res, A, M);
        A = mul(A, A, M);
        p >>= 1;
    }
    return res;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        ll a, b, n, M;
        scanf("%lld%lld%lld%lld", &a, &b, &n, &M);
        if (M == 1) {
            printf("0\n");
            continue;
        }
        if (n == 1) {
            printf("%lld\n", a % M);
            continue;
        }
        // Base vector: [b, a, (a+b)%M]
        vector<ll> base = {b % M, a % M, (a + b) % M};
        // Transition matrix
        mat T = {
            {1, 1, 0},
            {1, 0, 0},
            {1, 1, 1}
        };
        mat Tn = powmat(T, n - 2, M);
        // Multiply Tn * base
        vector<ll> res(3, 0);
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                res[i] = (res[i] + Tn[i][j] * base[j]) % M;
        printf("%lld\n", res[2]);
    }
    return 0;
}
