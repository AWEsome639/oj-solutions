#include <bits/stdc++.h>
using namespace std;

// MOD value
const int MOD = 1000000007;

// Matrix type
typedef vector<vector<long long>> Matrix;

// Multiply two matrices (A * B) modulo MOD
Matrix mat_mult(const Matrix &A, const Matrix &B, int M) {
    Matrix C(M, vector<long long>(M, 0));
    for (int i = 0; i < M; ++i) {
        for (int k = 0; k < M; ++k) {
            long long aik = A[i][k];
            for (int j = 0; j < M; ++j) {
                C[i][j] = (C[i][j] + aik * B[k][j]) % MOD;
            }
        }
    }
    return C;
}

// Matrix exponentiation: raise matrix A to power N
Matrix mat_pow(Matrix A, long long N, int M) {
    // Initialize result as identity matrix
    Matrix res(M, vector<long long>(M, 0));
    for (int i = 0; i < M; ++i) res[i][i] = 1;
    while (N > 0) {
        if (N & 1) res = mat_mult(res, A, M);
        A = mat_mult(A, A, M);
        N >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int M;
        long long N;
        cin >> M >> N;
        Matrix A(M, vector<long long>(M));
        for (int i = 0; i < M; ++i)
            for (int j = 0; j < M; ++j)
                cin >> A[i][j];
        Matrix res = mat_pow(A, N, M);
        for (int i = 0; i < M; ++i) {
            for (int j = 0; j < M; ++j) {
                cout << res[i][j];
                if (j + 1 < M) cout << ' ';
            }
            cout << '\n';
        }
    }
    return 0;
}
