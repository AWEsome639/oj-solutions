// Hydro bzoj-P4407 / BZOJ 4407 "Yu Shen Zhi Nu (hard version)"
// Compute sum_{i=1..n} sum_{j=1..m} gcd(i,j)^k mod 1e9+7, T queries.
// Let f(x)=x^k and h=f*mu (Dirichlet convolution).  Then
//   sum_{i,j} gcd(i,j)^k = sum_{d=1..min(n,m)} h(d)*floor(n/d)*floor(m/d).
// h is multiplicative and h(p^a)=p^(a*k)-p^((a-1)*k).
// Linear sieve keeps lowk[i]=low[i]^k (low = maximal power of spf(i)).
// Answer per query by quotient blocks with prefix sums of h.
#include <cstdio>

static const int MOD = 1000000007;
static const int MAXV = 5000000;

static int h[MAXV + 1];      // h values, then prefix sums in place
static int restA[MAXV + 1];  // i / low[i]
static int lowk[MAXV + 1];   // low[i]^k
static unsigned char vis[MAXV + 1];
static int primes[350005];
static int qn[2005], qm[2005];

static long long pwmod(long long b, int e) {
    long long r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    int T, K;
    if (scanf("%d %d", &T, &K) != 2) return 0;
    int L = 0;
    for (int i = 0; i < T; i++) {
        int n, m;
        if (scanf("%d %d", &n, &m) != 2) return 0;
        qn[i] = n;
        qm[i] = m;
        int mn = n < m ? n : m;
        if (mn > L) L = mn;
    }
    h[1] = 1;
    restA[1] = 1;
    lowk[1] = 1;
    int pc = 0;
    for (int i = 2; i <= L; i++) {
        if (!vis[i]) {
            vis[i] = 1;
            long long pv = pwmod(i, K);
            primes[pc++] = i;
            lowk[i] = (int)pv;
            h[i] = (int)((pv + MOD - 1) % MOD);
            restA[i] = 1;
        }
        for (int j = 0; j < pc; j++) {
            long long t = 1LL * i * primes[j];
            if (t > L) break;
            int p = primes[j];
            int ti = (int)t;
            vis[ti] = 1;
            if (i % p == 0) {
                long long hp = 1LL * lowk[i] * (lowk[p] - 1 + MOD) % MOD;
                lowk[ti] = (int)(1LL * lowk[i] * lowk[p] % MOD);
                restA[ti] = restA[i];
                h[ti] = (int)(hp * h[restA[i]] % MOD);
                break;
            } else {
                h[ti] = (int)(1LL * h[i] * h[p] % MOD);
                restA[ti] = i;
                lowk[ti] = lowk[p];
            }
        }
    }
    for (int i = 1; i <= L; i++) {
        int v = h[i] + h[i - 1];
        if (v >= MOD) v -= MOD;
        h[i] = v;
    }
    for (int q = 0; q < T; q++) {
        int n = qn[q], m = qm[q];
        if (n > m) { int tmp = n; n = m; m = tmp; }
        long long ans = 0;
        for (int l = 1, r; l <= n; l = r + 1) {
            int a = n / l;
            int b = m / l;
            int r1 = n / a;
            int r2 = m / b;
            r = r1 < r2 ? r1 : r2;
            long long s = h[r] - h[l - 1];
            if (s < 0) s += MOD;
            ans = (ans + s * a % MOD * b) % MOD;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
