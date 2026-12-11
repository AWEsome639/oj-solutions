// bzoj P2301 [HAOI2011] Problem B
// Count pairs (x,y) with a<=x<=b, c<=y<=d and gcd(x,y)=k.
// Approach: 2D prefix inclusion-exclusion + Mobius inversion + floor blocks.
//   G(N,M) = #{1<=x<=N, 1<=y<=M : gcd(x,y)=k}
//          = sum_{d<=min(N/k,M/k)} mu(d) * floor(N/(k*d)) * floor(M/(k*d))
//   answer = G(b,d) - G(a-1,d) - G(b,c-1) + G(a-1,c-1)
// C++14, scanf/printf only, pure ASCII.
#include <cstdio>
#include <algorithm>
using namespace std;

static const int MAXV = 50000;
static int mu[MAXV + 1];
static int muPref[MAXV + 1];
static int primes[5200];
static bool comp[MAXV + 1];

static void buildMu() {
    int pc = 0;
    mu[1] = 1;
    for (int i = 2; i <= MAXV; ++i) {
        if (!comp[i]) {
            primes[pc++] = i;
            mu[i] = -1;
        }
        for (int j = 0; j < pc; ++j) {
            int p = primes[j];
            long long v = (long long)i * p;
            if (v > MAXV) break;
            comp[v] = true;
            if (i % p == 0) {
                mu[v] = 0;
                break;
            }
            mu[v] = -mu[i];
        }
    }
    for (int i = 1; i <= MAXV; ++i)
        muPref[i] = muPref[i - 1] + mu[i];
}

// Pairs 1<=x<=n, 1<=y<=m with gcd(x,y)==k.
static long long solvePair(int n, int m, int k) {
    if (n < k || m < k) return 0;
    int N = n / k, M = m / k;
    int lim = N < M ? N : M;
    long long res = 0;
    for (int l = 1, r; l <= lim; l = r + 1) {
        int qn = N / l, qm = M / l;
        r = N / qn;
        int r2 = M / qm;
        if (r2 < r) r = r2;
        int c = muPref[r] - muPref[l - 1];
        if (c != 0) res += (long long)c * qn * qm;
    }
    return res;
}

int main() {
    buildMu();
    int q;
    if (scanf("%d", &q) != 1) return 0;
    while (q-- > 0) {
        int a, b, c, d, k;
        scanf("%d %d %d %d %d", &a, &b, &c, &d, &k);
        long long ans = solvePair(b, d, k) - solvePair(a - 1, d, k)
                      - solvePair(b, c - 1, k) + solvePair(a - 1, c - 1, k);
        printf("%lld\n", ans);
    }
    return 0;
}
