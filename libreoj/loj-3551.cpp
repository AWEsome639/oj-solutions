#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

// digit masks: segments a,b,c,d,e are bits 0..4
static int digitMask[10] = {
    /*0*/ (1 << 1) | (1 << 3),
    /*1*/ (1 << 1),
    /*2*/ (1 << 0) | (1 << 3),
    /*3*/ (1 << 0) | (1 << 1) | (1 << 2),
    /*4*/ (1 << 1) | (1 << 4),
    /*5*/ (1 << 0) | (1 << 2) | (1 << 4),
    /*6*/ (1 << 2) | (1 << 3),
    /*7*/ (1 << 0) | (1 << 1),
    /*8*/ (1 << 0) | (1 << 2) | (1 << 3) | (1 << 4),
    /*9*/ (1 << 0) | (1 << 1) | (1 << 2) | (1 << 4)
};

int M, q, S;
vector<int> stateMask;

int popc(int x) {
    int r = 0;
    while (x) { r += x & 1; x >>= 1; }
    return r;
}

// W[L][d]: number of L-step walks in the q-bit hypercube from a fixed
// mask to a fixed mask at Hamming distance d.
vector<long long> walkTable(int L) {
    int Q = 1 << q;
    vector<long long> dp(Q, 0);
    dp[0] = 1;
    for (int step = 0; step < L; step++) {
        vector<long long> nd(Q, 0);
        for (int m = 0; m < Q; m++) {
            if (!dp[m]) continue;
            for (int b = 0; b < q; b++) nd[m ^ (1 << b)] = (nd[m ^ (1 << b)] + dp[m]) % MOD;
        }
        dp.swap(nd);
    }
    vector<long long> agg(q + 1, 0);
    for (int m = 0; m < Q; m++) agg[popc(m)] = (agg[popc(m)] + dp[m]) % MOD;

    // binomial(q, d)
    vector<long long> C(q + 1, 1);
    for (int d = 0; d <= q; d++) {
        long long v = 1;
        for (int i = 0; i < d; i++) v = v * (q - i) / (i + 1);
        C[d] = v;
    }
    vector<long long> W(q + 1, 0);
    for (int d = 0; d <= q; d++) {
        W[d] = agg[d] * modpow(C[d] % MOD, MOD - 2) % MOD;
    }
    return W;
}

typedef vector<vector<long long>> Matrix;

Matrix mul(const Matrix &A, const Matrix &B) {
    Matrix C(S, vector<long long>(S, 0));
    for (int i = 0; i < S; i++)
        for (int k = 0; k < S; k++) {
            if (!A[i][k]) continue;
            for (int j = 0; j < S; j++)
                C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
        }
    return C;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    long long N, K, X;
    cin >> M >> N >> K >> X;
    q = 5 * M;
    S = 1;
    for (int i = 0; i < M; i++) S *= 10;

    stateMask.assign(S, 0);
    int p10 = 1;
    for (int j = 0; j < M; j++) {
        for (int x = 0; x < S; x++) {
            int d = (x / p10) % 10;
            stateMask[x] |= digitMask[d] << (5 * j);
        }
        p10 *= 10;
    }

    vector<long long> WK = walkTable((int)K);
    long long R = N % K;
    vector<long long> WR = walkTable((int)R);

    Matrix T(S, vector<long long>(S, 0));
    for (int a = 0; a < S; a++)
        for (int b = 0; b < S; b++) {
            int d = popc(stateMask[a] ^ stateMask[b]);
            T[a][b] = WK[d];
        }

    long long B = N / K;
    Matrix P(S, vector<long long>(S, 0));
    for (int i = 0; i < S; i++) P[i][i] = 1;
    Matrix base = T;
    while (B) {
        if (B & 1) P = mul(P, base);
        base = mul(base, base);
        B >>= 1;
    }

    int start = (int)X;
    vector<long long> ans(S, 0);
    for (int c = 0; c < S; c++) {
        long long sum = 0;
        for (int b = 0; b < S; b++) {
            int d = popc(stateMask[b] ^ stateMask[c]);
            sum = (sum + P[start][b] * WR[d]) % MOD;
        }
        ans[c] = sum;
    }

    for (int i = 0; i < S; i++) cout << ans[i] << "\n";
    return 0;
}
// Time: O(S^3 log(N/K) + 2^(5M) * (5M) * K), Memory: O(S^2 + 2^(5M))
