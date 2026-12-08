#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
typedef long long ll;
static const int MOD = 998244353;
static int readInt() {
    int c = getchar_unlocked();
    while (c < '0' || c > '9') { if (c == EOF) return -1; c = getchar_unlocked(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar_unlocked(); }
    return x;
}
int main() {
    int n = readInt(), m = readInt(), k = readInt();
    if (n < 0) return 0;
    int N = 1 << n;
    vector<int> c(N, 0);
    for (int i = 0; i < m; i++) {
        int s = readInt();
        if (s >= 0) c[s]++;
    }
    // zeta transform: c[mask] = number of sets contained in mask
    for (int b = 0; b < n; b++)
        for (int mask = 0; mask < N; mask++)
            if (mask >> b & 1) {
                int v = c[mask] + c[mask ^ (1 << b)];
                if (v >= MOD) v -= MOD;
                c[mask] = v;
            }
    // P[x] = sum_{j<=k} C(x, j)
    vector<int> fact(m + 1), invfact(m + 1);
    fact[0] = 1;
    for (int i = 1; i <= m; i++) fact[i] = (ll)fact[i - 1] * i % MOD;
    auto pw = [](ll b, ll e) { ll r = 1; b %= MOD; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; };
    invfact[m] = (int)pw(fact[m], MOD - 2);
    for (int i = m; i > 0; i--) invfact[i - 1] = (ll)invfact[i] * i % MOD;
    vector<int> P(m + 1, 0);
    for (int x = 0; x <= m; x++) {
        int lim = k < x ? k : x;
        ll s = 0;
        for (int j = 0; j <= lim; j++)
            s += (ll)fact[x] * invfact[j] % MOD * invfact[x - j] % MOD;
        P[x] = (int)(s % MOD);
    }
    ll ans = 0;
    for (int mask = 0; mask < N; mask++) {
        int pc = __builtin_popcount((unsigned)mask);
        int v = P[c[mask]];
        if ((n - pc) & 1) ans -= v; else ans += v;
    }
    ans %= MOD; if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
