#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    const int MAXN = 1000000;
    static bool comp[MAXN + 1];
    vector<int> pi(MAXN + 1, 0);
    comp[0] = comp[1] = true;
    for (int i = 2; (ll)i * i <= MAXN; ++i)
        if (!comp[i]) for (int j = i * i; j <= MAXN; j += i) comp[j] = true;
    for (int i = 1; i <= MAXN; ++i) pi[i] = pi[i - 1] + (!comp[i] ? 1 : 0);
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; ++tc) {
        int N, K;
        scanf("%d %d", &N, &K);
        vector<int> ps(K);
        for (int i = 0; i < K; ++i) scanf("%d", &ps[i]);
        sort(ps.begin(), ps.end());
        ps.erase(unique(ps.begin(), ps.end()), ps.end());
        int k = ps.size();
        ll ans = 0;
        if (N >= 2) {
            ll notDiv = 0;
            for (int mask = 0; mask < (1 << k); ++mask) {
                ll prod = 1; bool ok = true;
                for (int i = 0; i < k; ++i) if (mask & (1 << i)) {
                    prod *= ps[i];
                    if (prod > N) { ok = false; break; }
                }
                if (!ok) continue;
                ll term = N / prod;
                if (__builtin_popcount((unsigned)mask) & 1) notDiv -= term;
                else notDiv += term;
            }
            int givenPrimesLE = 0;
            for (int p : ps) if (p <= N) ++givenPrimesLE;
            ll primesNotGiven = pi[N] - givenPrimesLE;
            ans = notDiv - 1 - primesNotGiven; // exclude 1 and primes
            if (ans < 0) ans = 0;
        }
        printf("Case %d: %lld\n", tc, ans);
    }
    return 0;
}
