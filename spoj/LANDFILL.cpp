#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int N, K;
ll Budget;
vector<ll> H, E, C;
const ll BIG = (ll)4e18;
bool feasible(ll V) {
    int bits = K - 1;
    int M = 1 << bits, limit = M - 1;
    vector<ll> dp(M, BIG), nd(M, BIG);
    dp[0] = 0;
    for (int i = 0; i < N; i++) {
        fill(nd.begin(), nd.end(), BIG);
        for (int m = 0; m < M; m++) {
            if (dp[m] >= BIG) continue;
            ll elev0 = 0;
            for (int b = 0; b < bits; b++) if ((m >> b) & 1) { int j = i - 1 - b; if (j >= 0) elev0 += E[j]; }
            for (int c = 0; c <= 1; c++) {
                ll elev = elev0 + (c ? E[i] : 0);
                if (H[i] + elev < V) continue;
                ll nc = dp[m] + (c ? C[i] : 0);
                int nm = ((m << 1) | c) & limit;
                if (nc < nd[nm]) nd[nm] = nc;
            }
        }
        dp.swap(nd);
    }
    ll best = BIG;
    for (int m = 0; m < M; m++) best = min(best, dp[m]);
    return best <= Budget;
}
int main() {
    if (scanf("%d %lld %d", &N, &Budget, &K) != 3) return 0;
    H.resize(N); E.resize(N); C.resize(N);
    for (int i = 0; i < N; i++) scanf("%lld %lld %lld", &H[i], &E[i], &C[i]);
    ll lo = 0, hi = 0;
    for (int i = 0; i < N; i++) hi = max(hi, H[i]);
    for (int i = 0; i < N; i++) hi += E[i];
    lo = 0;
    if (feasible(hi)) { printf("%lld\n", hi); return 0; }
    while (lo < hi) {
        ll mid = lo + (hi - lo + 1) / 2;
        if (feasible(mid)) lo = mid; else hi = mid - 1;
    }
    printf("%lld\n", lo);
    return 0;
}
