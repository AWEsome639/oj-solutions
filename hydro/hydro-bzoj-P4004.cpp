// BZOJ 4004 / Hydro bzoj-P4004 "Zhuang Bei Gou Mai" (equipment purchase)
// n items, each an integer vector of m attributes (0 <= a <= 1000), cost c_i.
// Buy as many items as possible while their vectors stay linearly independent
// (over the reals), and among all maximum-size choices minimize total cost.
//
// Independent sets of vectors form a matroid, so the greedy that scans items
// in increasing cost and keeps every vector independent of the kept ones is
// optimal.
//
// Independence tests are done with Gaussian elimination modulo a large prime.
// If integer vectors are linearly dependent over Q they are dependent modulo
// every prime, so modular elimination never keeps a dependent set (no false
// positives); a Q-independent set can only be rejected if the prime divides a
// relevant minor, which is negligible for p = 1e9+7 and entries <= 1000.
//
// Complexity O(n * m * min(n,m)) time, O(n*m + m*m) memory.

#include <cstdio>
#include <algorithm>

static const int MOD = 1000000007;

int n, m;
static int a[505][505];
static int bas[505][505];   // bas[c] is a basis row with pivot 1 in column c
static bool has[505];
static int cost[505];
static int ord[505];

static long long modpow(long long b, long long e) {
    long long r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main(void) {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (scanf("%d", &a[i][j]) != 1) return 0;
    for (int i = 0; i < n; i++)
        if (scanf("%d", &cost[i]) != 1) return 0;
    for (int i = 0; i < n; i++) ord[i] = i;
    std::sort(ord, ord + n, [](int x, int y) { return cost[x] < cost[y]; });

    int cnt = 0;
    long long total = 0;
    static int v[505];
    for (int t = 0; t < n; t++) {
        int idx = ord[t];
        for (int j = 0; j < m; j++) v[j] = a[idx][j];
        for (int col = 0; col < m; col++) {
            if (v[col] == 0) continue;
            if (!has[col]) {
                long long inv = modpow(v[col], MOD - 2);
                for (int j = col; j < m; j++) {
                    v[j] = (int)(v[j] * inv % MOD);
                }
                for (int j = col; j < m; j++) bas[col][j] = v[j];
                has[col] = true;
                cnt++;
                total += cost[idx];
                break;
            }
            long long f = v[col];
            for (int j = col; j < m; j++) {
                int nv = (int)((v[j] - f * bas[col][j]) % MOD);
                if (nv < 0) nv += MOD;
                v[j] = nv;
            }
        }
    }
    printf("%d %lld\n", cnt, total);
    return 0;
}
