#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
const int MOD = 1000000007;
const int N = 1000000;

static inline ll pw(ll b, ll e) {
    ll r = 1; b %= MOD;
    while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

static int mu[N + 1];
static bool comp[N + 1];
static int primes[80000];
static int f[N + 1], invf[N + 1];
static int G[N + 1], gpre[N + 1], igpre[N + 1];
static int tpre[N + 1], itpre[N + 1];

int main() {
    int pc = 0;
    mu[1] = 1;
    for (int i = 2; i <= N; i++) {
        if (!comp[i]) { primes[pc++] = i; mu[i] = -1; }
        for (int j = 0; j < pc && (ll)i * primes[j] <= N; j++) {
            comp[i * primes[j]] = true;
            if (i % primes[j] == 0) { mu[i * primes[j]] = 0; break; }
            mu[i * primes[j]] = -mu[i];
        }
    }
    f[0] = 0; f[1] = 1;
    for (int i = 2; i <= N; i++) { ll v = (ll)f[i - 1] + f[i - 2]; if (v >= MOD) v -= MOD; f[i] = (int)v; }
    // batch inverse of f
    tpre[0] = 1;
    for (int i = 1; i <= N; i++) tpre[i] = (int)((ll)tpre[i - 1] * f[i] % MOD);
    itpre[N] = (int)pw(tpre[N], MOD - 2);
    for (int i = N; i >= 1; i--) {
        itpre[i - 1] = (int)((ll)itpre[i] * f[i] % MOD);
        invf[i] = (int)((ll)tpre[i - 1] * itpre[i] % MOD);
    }
    for (int i = 1; i <= N; i++) G[i] = 1;
    for (int k = 1; k <= N; k++) {
        if (!mu[k]) continue;
        if (mu[k] == 1) {
            for (int t = k; t <= N; t += k) { int d = t / k; G[t] = (int)((ll)G[t] * f[d] % MOD); }
        } else {
            for (int t = k; t <= N; t += k) { int d = t / k; G[t] = (int)((ll)G[t] * invf[d] % MOD); }
        }
    }
    gpre[0] = 1;
    for (int i = 1; i <= N; i++) gpre[i] = (int)((ll)gpre[i - 1] * G[i] % MOD);
    igpre[N] = (int)pw(gpre[N], MOD - 2);
    for (int i = N; i >= 1; i--) igpre[i - 1] = (int)((ll)igpre[i] * G[i] % MOD);

    int T;
    scanf("%d", &T);
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        int mn = min(n, m);
        ll ans = 1;
        int l = 1;
        while (l <= mn) {
            int qn = n / l, qm = m / l;
            int r = min(n / qn, m / qm);
            ll term = (ll)gpre[r] * igpre[l - 1] % MOD;
            ans = ans * pw(term, (ll)qn * qm) % MOD;
            l = r + 1;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
