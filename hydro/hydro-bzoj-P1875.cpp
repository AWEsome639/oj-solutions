// BZOJ 1875 [SDOI2009] HH's walk
// Count walks of length exactly t from a to b in an undirected multigraph,
// where two consecutive edges of a walk must not be the same physical edge
// traversed back and forth (the walk may not go straight back the way it came).
// Answer modulo 45989.
//
// Model: a walk is a sequence of directed edges. State = directed edge, so
// there are 2*m states (<= 120). From directed edge (u -> v) we may continue
// with any directed edge (v -> w) whose physical edge differs from the edge
// just used, i.e. skip the reverse state of the current state only.
// The transfer matrix has size 2m, and t can be as large as 2^30, so the answer
// is s * M^(t-1) summed over states that end in b, computed by binary
// exponentiation of the matrix. Complexity O((2m)^3 * log t).
//
// Written with scanf/printf only (C++14).

#include <cstdio>
#include <cstring>

static const int MOD = 45989;
static const int MAXK = 128;

static int K;

// C = A * B, all matrices K x K, C must not alias A or B.
static void matMul(const int A[][MAXK], const int B[][MAXK], int C[][MAXK]) {
    static unsigned long long acc[MAXK];
    for (int i = 0; i < K; i++) {
        for (int j = 0; j < K; j++) acc[j] = 0;
        const int *Ai = A[i];
        for (int k = 0; k < K; k++) {
            const int aik = Ai[k];
            if (aik == 0) continue;
            const int *Bk = B[k];
            const unsigned long long x = (unsigned long long)aik;
            for (int j = 0; j < K; j++) acc[j] += x * (unsigned long long)Bk[j];
        }
        for (int j = 0; j < K; j++) C[i][j] = (int)(acc[j] % (unsigned long long)MOD);
    }
}

// s = s * A (row vector in front)
static void vecMul(int s[], const int A[][MAXK]) {
    static unsigned long long acc[MAXK];
    for (int j = 0; j < K; j++) acc[j] = 0;
    for (int i = 0; i < K; i++) {
        const int si = s[i];
        if (si == 0) continue;
        const int *Ai = A[i];
        const unsigned long long x = (unsigned long long)si;
        for (int j = 0; j < K; j++) acc[j] += x * (unsigned long long)Ai[j];
    }
    for (int j = 0; j < K; j++) s[j] = (int)(acc[j] % (unsigned long long)MOD);
}

static int eu[64], ev[64];
static int tailOf[MAXK], headOf[MAXK];
static int Mt[MAXK][MAXK], Tmp[MAXK][MAXK], Cur[MAXK][MAXK];

int main() {
    int n, m;
    long long t;
    int a, b;
    if (scanf("%d %d %lld %d %d", &n, &m, &t, &a, &b) != 5) return 0;
    for (int i = 0; i < m; i++) {
        if (scanf("%d %d", &eu[i], &ev[i]) != 2) return 0;
    }

    if (t == 0) {
        // Empty walk: only from a to a.
        printf("%d\n", (a == b) ? (1 % MOD) : 0);
        return 0;
    }
    if (m == 0) {
        printf("0\n");
        return 0;
    }
    if (a < 0 || a >= n || b < 0 || b >= n) {
        printf("0\n");
        return 0;
    }

    K = 2 * m;
    for (int e = 0; e < m; e++) {
        // state 2*e : eu[e] -> ev[e]
        // state 2*e+1 : ev[e] -> eu[e]
        tailOf[2 * e] = eu[e];
        headOf[2 * e] = ev[e];
        tailOf[2 * e + 1] = ev[e];
        headOf[2 * e + 1] = eu[e];
    }

    for (int i = 0; i < K; i++) {
        for (int j = 0; j < K; j++) Mt[i][j] = 0;
    }
    for (int i = 0; i < K; i++) {
        const int h = headOf[i];
        const int rev = i ^ 1;  // reverse state of the same physical edge
        for (int j = 0; j < K; j++) {
            if (j == rev) continue;
            if (tailOf[j] == h) Mt[i][j] = 1;
        }
    }

    // Initial vector: states whose tail is a (the walk starts with that edge).
    static int s[MAXK];
    for (int i = 0; i < K; i++) s[i] = (tailOf[i] == a) ? 1 : 0;

    // s = s * M^(t-1)
    long long e = t - 1;
    for (int i = 0; i < K; i++)
        for (int j = 0; j < K; j++) Cur[i][j] = Mt[i][j];
    while (e > 0) {
        if (e & 1LL) vecMul(s, Cur);
        e >>= 1;
        if (e > 0) {
            matMul(Cur, Cur, Tmp);
            memcpy(Cur, Tmp, sizeof(int) * MAXK * MAXK);
        }
    }

    long long ans = 0;
    for (int i = 0; i < K; i++) {
        if (headOf[i] == b) ans += s[i];
    }
    printf("%d\n", (int)(ans % MOD));
    return 0;
}
