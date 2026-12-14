#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353LL;

typedef vector<vector<long long>> Matrix;

Matrix multiply(const Matrix &A, const Matrix &B) {
    int a = A.size(), b = A[0].size(), c = B[0].size();
    Matrix C(a, vector<long long>(c, 0));
    for (int i = 0; i < a; ++i)
        for (int k = 0; k < b; ++k) {
            if (A[i][k] == 0) continue;
            long long aik = A[i][k];
            for (int j = 0; j < c; ++j) {
                C[i][j] = (C[i][j] + aik * B[k][j]) % MOD;
            }
        }
    return C;
}

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

long long determinant(Matrix A) {
    int n = A.size();
    long long det = 1;
    for (int i = 0; i < n; ++i) {
        int piv = -1;
        for (int r = i; r < n; ++r) if (A[r][i] != 0) { piv = r; break; }
        if (piv == -1) return 0;
        if (piv != i) { swap(A[i], A[piv]); det = (MOD - det) % MOD; }
        det = det * A[i][i] % MOD;
        long long inv = modpow(A[i][i], MOD - 2);
        for (int r = i + 1; r < n; ++r) {
            long long f = A[r][i] * inv % MOD;
            if (f == 0) continue;
            for (int j = i; j < n; ++j) {
                A[r][j] = (A[r][j] - f * A[i][j] % MOD + MOD) % MOD;
            }
        }
    }
    return det;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int k;
        cin >> k;
        vector<int> n(k + 1);
        for (int i = 1; i <= k; ++i) cin >> n[i];
        vector<int> m(k);
        for (int j = 1; j < k; ++j) cin >> m[j];
        vector<Matrix> A(k);
        for (int j = 1; j < k; ++j) {
            A[j].assign(n[j], vector<long long>(n[j + 1], 0));
            for (int e = 0; e < m[j]; ++e) {
                int u, v;
                cin >> u >> v;
                A[j][u - 1][v - 1] = 1;
            }
        }
        Matrix M = A[1];
        for (int j = 2; j < k; ++j) M = multiply(M, A[j]);
        cout << determinant(M) << "\n";
    }
    return 0;
}
// Time: O(k * n1 * nmax^2 + n1^3), Memory: O(n1 * nmax)
