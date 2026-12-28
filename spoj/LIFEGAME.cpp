#include <bits/stdc++.h>
using namespace std;

using Matrix = vector<vector<long long>>;

Matrix mat_mul(const Matrix &A, const Matrix &B, long long mod) {
    int n = (int)A.size();
    Matrix C(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            if (A[i][k] == 0) continue;
            long long aik = A[i][k];
            for (int j = 0; j < n; ++j) {
                C[i][j] = (C[i][j] + aik * B[k][j]) % mod;
            }
        }
    }
    return C;
}

Matrix mat_pow(Matrix base, long long exp, long long mod) {
    int n = (int)base.size();
    Matrix res(n, vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) res[i][i] = 1;
    while (exp > 0) {
        if (exp & 1) res = mat_mul(res, base, mod);
        base = mat_mul(base, base, mod);
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int caseNo = 1;
    while (true) {
        int N;
        long long M, L;
        cin >> N >> M >> L;
        if (N == 0 && M == 0 && L == 0) break;

        int K = 3 * N * (N - 1) + 1;

        // read initial values in row order
        vector<long long> v(K);
        for (int i = 0; i < K; ++i) cin >> v[i];

        // build axial coordinates
        vector<pair<int,int>> coord(K);
        int idx = 0;
        for (int r = -(N-1); r <= N-1; ++r) {
            int qmin = max(-(N-1), -r - (N-1));
            int qmax = min(N-1, -r + (N-1));
            for (int q = qmin; q <= qmax; ++q) {
                coord[idx++] = {r, q};
            }
        }

        // neighbor offsets
        int dr[6] = {1, -1, 0, 0, 1, -1};
        int dq[6] = {0, 0, 1, -1, -1, 1};

        // build transition matrix A
        Matrix A(K, vector<long long>(K, 0));
        for (int i = 0; i < K; ++i) {
            A[i][i] = 1;
            int r = coord[i].first;
            int q = coord[i].second;
            for (int d = 0; d < 6; ++d) {
                int nr = r + dr[d];
                int nq = q + dq[d];
                // find index of neighbor
                for (int j = 0; j < K; ++j) {
                    if (coord[j].first == nr && coord[j].second == nq) {
                        A[i][j] = 1;
                        break;
                    }
                }
            }
        }

        // compute A^L mod M
        Matrix P = mat_pow(A, L, M);

        // compute v' = P * v mod M
        vector<long long> vp(K, 0);
        for (int i = 0; i < K; ++i) {
            long long s = 0;
            for (int j = 0; j < K; ++j) {
                s = (s + P[i][j] * v[j]) % M;
            }
            vp[i] = s;
        }

        // sum all entries
        long long total = 0;
        for (long long x : vp) total += x;

        cout << "Case " << caseNo++ << ": " << total << "\n";
    }

    return 0;
}
