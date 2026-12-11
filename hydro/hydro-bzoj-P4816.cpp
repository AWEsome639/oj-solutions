// bzoj#4816 [Sdoi2017] Shuzi Biaoge (Number Table)
// Task: answer = prod_{i=1..n} prod_{j=1..m} f[gcd(i,j)] (mod 1e9+7),
//       where f is Fibonacci with f[1]=f[2]=1; T independent queries.
//
// Derivation:
//  1) Group pairs by d = gcd(i,j).  Let c(d) = #{(i,j) : 1<=i<=n, 1<=j<=m, gcd(i,j)=d}.
//     Then answer = prod_{d} f[d]^{c(d)}.
//  2) c(d) = #{x<=n/d, y<=m/d : gcd(x,y)=1}
//          = sum_{k>=1} mu[k] * floor(n/(d*k)) * floor(m/(d*k)).
//     (classic Mobius inversion: sum_{k} mu[k] * floor(X/k) floor(Y/k) counts coprime pairs)
//  3) Substitute T = d*k:
//       answer = prod_{T>=1} ( prod_{d|T} f[d]^{mu(T/d)} )^{ floor(n/T) * floor(m/T) }.
//     Define G[T] = prod_{d|T} f[d]^{mu(T/d)} (mod p).  G is built in O(N log N):
//     for every d and every multiple T = d*k with mu[k] != 0 multiply by
//     f[d] (mu[k] = +1) or by f[d]^{-1} (mu[k] = -1).
//  4) Let Pre[i] = prod_{T=1..i} G[T].  For one query, the pairs
//     (floor(n/T), floor(m/T)) are constant on blocks [l, r] with
//     r = min(n/(n/l), m/(m/l)); the block contributes
//       ( Pre[r] * Pre[l-1]^{-1} )^{ (n/l)*(m/l) }.
//     Number of blocks per query is O(sqrt(n)+sqrt(m)).
//
// Complexity: O(N log N + N) preprocessing, O((sqrt n + sqrt m) log(nm)) per query.
// (mod p is a prime > any value used, so all Fibonacci values up to 1e6 are
//  invertible; this was checked programmatically: no fib[i] == 0 (mod 1e9+7)
//  for i <= 1e6+5.)
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

typedef long long ll;
const int MOD = 1000000007;
const int MAXN = 1000005;

static int mu[MAXN];
static bool comp[MAXN];
static int primes[80000], pcnt;
static int fib[MAXN], invfib[MAXN];
static int G[MAXN];
static int pref[MAXN], ipref[MAXN];
static int prod[MAXN];
static int qn[100005], qm[100005];   // T <= 1000 in the statement; sized generously

static int modpow(ll b, ll e) {
    ll r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

// Mobius function by linear sieve, 1..n
static void sieveMu(int n) {
    mu[1] = 1;
    for (int i = 2; i <= n; i++) {
        if (!comp[i]) { primes[pcnt++] = i; mu[i] = -1; }
        for (int j = 0; j < pcnt; j++) {
            int p = primes[j];
            if ((ll)i * p > n) break;
            comp[i * p] = true;
            if (i % p == 0) { mu[i * p] = 0; break; }
            mu[i * p] = -mu[i];
        }
    }
}

// Batch inversion over indices 1..n (all a[i] must be non-zero mod p):
// one modpow for the whole array, then O(n) multiplications.
static void batchInv(int *a, int *inv, int n) {
    prod[1] = a[1];
    for (int i = 2; i <= n; i++) prod[i] = (int)((ll)prod[i - 1] * a[i] % MOD);
    ll cur = modpow(prod[n], MOD - 2);
    for (int i = n; i >= 1; i--) {
        inv[i] = (int)(cur * (i > 1 ? (ll)prod[i - 1] : 1LL) % MOD);
        cur = cur * a[i] % MOD;
    }
}

// Same, but for indices 0..n
static void batchInv0(int *a, int *inv, int n) {
    prod[0] = a[0];
    for (int i = 1; i <= n; i++) prod[i] = (int)((ll)prod[i - 1] * a[i] % MOD);
    ll cur = modpow(prod[n], MOD - 2);
    for (int i = n; i >= 0; i--) {
        inv[i] = (int)(cur * (i > 0 ? (ll)prod[i - 1] : 1LL) % MOD);
        cur = cur * a[i] % MOD;
    }
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    int N = 1;
    for (int i = 0; i < T; i++) {
        if (scanf("%d %d", &qn[i], &qm[i]) != 2) { qn[i] = qm[i] = 1; }
        if (qn[i] > qm[i]) { int t = qn[i]; qn[i] = qm[i]; qm[i] = t; }
        if (qn[i] > N) N = qn[i];
    }
    sieveMu(N);

    // Fibonacci f[1]=f[2]=1
    fib[1] = 1;
    if (N >= 2) fib[2] = 1;
    for (int i = 3; i <= N; i++) {
        int v = fib[i - 1] + fib[i - 2];
        if (v >= MOD) v -= MOD;
        fib[i] = v;
    }
    batchInv(fib, invfib, N);   // invfib[d] = f[d]^{-1}

    // G[T] = prod_{d|T} f[d]^{mu[T/d]}
    for (int i = 1; i <= N; i++) G[i] = 1;
    for (int d = 1; d <= N; d++) {
        int fd = fib[d], ifd = invfib[d];
        for (int k = 1; (ll)d * k <= N; k++) {
            int mk = mu[k];
            if (mk == 1) G[d * k] = (int)((ll)G[d * k] * fd % MOD);
            else if (mk == -1) G[d * k] = (int)((ll)G[d * k] * ifd % MOD);
        }
    }

    // prefix products of G and their inverses
    pref[0] = 1;
    for (int i = 1; i <= N; i++) pref[i] = (int)((ll)pref[i - 1] * G[i] % MOD);
    batchInv0(pref, ipref, N);

    for (int qi = 0; qi < T; qi++) {
        int n = qn[qi], m = qm[qi];   // n <= m
        ll ans = 1;
        int l = 1;
        while (l <= n) {
            int r1 = n / (n / l);
            int r2 = (m / l == 0) ? n : m / (m / l);
            int r = r1 < r2 ? r1 : r2;
            if (r > n) r = n;
            int base = (int)((ll)pref[r] * ipref[l - 1] % MOD);
            ll cnt = (ll)(n / l) * (ll)(m / l);
            ans = ans * modpow(base, cnt) % MOD;
            l = r + 1;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
