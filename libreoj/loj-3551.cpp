#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

struct Mat {
    int n;
    vector<vector<long long> > a;
    Mat(int n_ = 0) : n(n_), a(n_, vector<long long>(n_, 0)) {}
};

// C = A * B  (mod MOD); uses transposed B and __int128 accumulation
static Mat mul(const Mat &A, const Mat &B) {
    int n = A.n;
    Mat BT(n), C(n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            BT.a[j][i] = B.a[i][j];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            unsigned __int128 s = 0;
            const long long *rowA = &A.a[i][0];
            const long long *rowB = &BT.a[j][0];
            for (int k = 0; k < n; k++)
                s += (unsigned long long)rowA[k] * (unsigned long long)rowB[k];
            C.a[i][j] = (long long)(s % (unsigned long long)MOD);
        }
    }
    return C;
}

// Number of L-step walks in the q-dimensional hypercube from a fixed vertex
// to a fixed vertex at Hamming distance d, for d = 0..q.
// Distance DP: from distance d, flipping a differing bit -> d-1 (d ways),
// flipping an equal bit -> d+1 (q-d ways). Exponentiate the (q+1)x(q+1) matrix.
static vector<long long> walkTable(int q, long long L) {
    int n = q + 1;
    Mat A(n);
    for (int d = 0; d <= q; d++) {
        if (d > 0) A.a[d][d - 1] = d;
        if (d < q) A.a[d][d + 1] = q - d;
    }
    vector<long long> v(n, 0);
    v[0] = 1;
    while (L > 0) {
        if (L & 1) {
            vector<long long> nv(n, 0);
            for (int i = 0; i < n; i++) {
                if (!v[i]) continue;
                for (int j = 0; j < n; j++) {
                    nv[j] = (nv[j] + v[i] * A.a[i][j]) % MOD;
                }
            }
            v.swap(nv);
        }
        L >>= 1;
        if (L > 0) A = mul(A, A);
    }
    // v[d] is the aggregate over all C(q,d) vertices at distance d; divide it out.
    long long C = 1;
    for (int d = 0; d <= q; d++) {
        if (d > 0) C = C * (q - d + 1) / d;
        v[d] = v[d] * modpow(C % MOD, MOD - 2) % MOD;
    }
    return v;
}

// Masks observed from the five-segment figure (bits 0..4 = segments a..e).
static int digitMask[10] = {
    (1 << 1) | (1 << 3),                          // 0: b,d
    (1 << 1),                                     // 1: b
    (1 << 0) | (1 << 3),                          // 2: a,d
    (1 << 0) | (1 << 1) | (1 << 2),               // 3: a,b,c
    (1 << 1) | (1 << 4),                          // 4: b,e
    (1 << 0) | (1 << 2) | (1 << 4),               // 5: a,c,e
    (1 << 2) | (1 << 3),                          // 6: c,d
    (1 << 0) | (1 << 1),                          // 7: a,b
    (1 << 0) | (1 << 2) | (1 << 3) | (1 << 4),    // 8: a,c,d,e
    (1 << 0) | (1 << 1) | (1 << 2) | (1 << 4)     // 9: a,b,c,e
};

int popc(int x) {
    int r = 0;
    while (x) { r += x & 1; x >>= 1; }
    return r;
}

int main() {
    long long M, N, K, X;
    if (!(cin >> M >> N >> K >> X)) return 0;
    int m = (int)M;
    int q = 5 * m;
    int S = 1;
    for (int i = 0; i < m; i++) S *= 10;

    vector<int> stateMask(S, 0);
    int p10 = 1;
    for (int pos = 0; pos < m; pos++) {
        for (int x = 0; x < S; x++) {
            int d = (x / p10) % 10;
            stateMask[x] |= digitMask[d] << (5 * pos);
        }
        p10 *= 10;
    }

    // Precomputed Hamming distances between legal states.
    vector<vector<int> > dist(S, vector<int>(S));
    for (int a = 0; a < S; a++)
        for (int b = 0; b < S; b++)
            dist[a][b] = popc(stateMask[a] ^ stateMask[b]);

    vector<long long> WK = walkTable(q, K);       // whole K-step blocks
    vector<long long> WR = walkTable(q, N % K);   // trailing remainder

    Mat T(S);
    for (int a = 0; a < S; a++)
        for (int b = 0; b < S; b++)
            T.a[a][b] = WK[dist[a][b]];

    // Row vector e_X * T^B  by binary exponentiation (matrix squaring).
    long long B = N / K;
    vector<long long> row(S, 0);
    row[(int)X] = 1;
    while (B > 0) {
        if (B & 1) {
            vector<long long> nr(S, 0);
            for (int i = 0; i < S; i++) {
                if (!row[i]) continue;
                for (int j = 0; j < S; j++)
                    nr[j] = (nr[j] + row[i] * T.a[i][j]) % MOD;
            }
            row.swap(nr);
        }
        B >>= 1;
        if (B > 0) T = mul(T, T);
    }

    for (int c = 0; c < S; c++) {
        long long sum = 0;
        for (int b = 0; b < S; b++) {
            if (!row[b] || !WR[dist[b][c]]) continue;
            sum = (sum + row[b] * WR[dist[b][c]]) % MOD;
        }
        cout << sum << "\n";
    }
    return 0;
}
