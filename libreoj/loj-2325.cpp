#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

long long power(long long a, long long b) {
    long long r = 1;
    while (b) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

typedef vector<vector<long long>> Matrix;

Matrix mul(const Matrix &A, const Matrix &B, int S) {
    Matrix C(S, vector<long long>(S, 0));
    for (int i = 0; i < S; ++i)
        for (int k = 0; k < S; ++k) if (A[i][k])
            for (int j = 0; j < S; ++j)
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
    return C;
}

Matrix matpow(Matrix A, long long e, int S) {
    Matrix R(S, vector<long long>(S, 0));
    for (int i = 0; i < S; ++i) R[i][i] = 1;
    while (e) {
        if (e & 1) R = mul(R, A, S);
        A = mul(A, A, S);
        e >>= 1;
    }
    return R;
}

int main() {
    int T, m, k;
    scanf("%d %d %d", &T, &m, &k);

    map<vector<int>, int> id;
    vector<vector<int>> states;
    vector<int> init(m, 0);
    init[m - 1] = 1;
    id[init] = 0; states.push_back(init);

    queue<int> q; q.push(0);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        vector<int> c = states[u];
        int S = 0;
        for (int x : c) S += x;
        for (int j = 0; j < m; ++j) {
            if (c[j] == 0) continue;
            vector<int> nc = c;
            nc[j]--;
            if (j == 0) {
                // dies
            } else {
                nc[j - 1]++;
                if (S < k) nc[m - 1]++;
            }
            if (!id.count(nc)) {
                id[nc] = (int)states.size();
                states.push_back(nc);
                q.push(id[nc]);
            }
        }
    }

    int S = (int)states.size();
    Matrix M(S, vector<long long>(S, 0));
    vector<long long> r(S, 0);

    for (int u = 0; u < S; ++u) {
        vector<int> c = states[u];
        int tot = 0;
        for (int x : c) tot += x;
        long long inv = power(tot + 1, MOD - 2);
        r[u] = inv;
        // boss attack: stay
        M[u][u] = (M[u][u] + inv) % MOD;
        for (int j = 0; j < m; ++j) {
            if (c[j] == 0) continue;
            vector<int> nc = c;
            nc[j]--;
            if (j != 0) {
                nc[j - 1]++;
                if (tot < k) nc[m - 1]++;
            }
            int v = id[nc];
            long long p = (long long)c[j] * inv % MOD;
            M[u][v] = (M[u][v] + p) % MOD;
        }
    }

    // column vector recurrence: v_{t+1} = r + M v_t
    Matrix A = M;

    while (T--) {
        long long n; scanf("%lld", &n);
        // augmented B = [A, r; 0, 1]; B^n last column = sum_{i=0}^{n-1} A^i r
        Matrix B(S + 1, vector<long long>(S + 1, 0));
        for (int i = 0; i < S; ++i) {
            for (int j = 0; j < S; ++j) B[i][j] = A[i][j];
            B[i][S] = r[i];
        }
        B[S][S] = 1;
        Matrix E = matpow(B, n, S + 1);
        printf("%lld\n", E[0][S]);
    }
    return 0;
}
// Time: O(T * S^3 log n), Memory: O(S^2)
