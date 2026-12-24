#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static ll modpow(ll a, ll e) {
    ll r = 1 % MOD;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> a;
    while (T--) {
        int N;
        scanf("%d", &N);
        a.resize(N);
        int mn = INT_MAX, mx = INT_MIN;
        for (int i = 0; i < N; ++i) { scanf("%d", &a[i]); mn = min(mn, a[i]); mx = max(mx, a[i]); }
        if (mn == mx) {
            ll sub = (ll)N * (N + 1) / 2 % MOD;
            ll subseq = (modpow(2, N) - 1 + MOD) % MOD;
            printf("%lld %lld\n", sub, subseq);
            continue;
        }
        int cmin = 0, cmax = 0;
        for (int x : a) { if (x == mn) ++cmin; if (x == mx) ++cmax; }
        ll subCnt = 0;
        int lastMin = -1, lastMax = -1;
        for (int i = 0; i < N; ++i) {
            if (a[i] == mn) lastMin = i;
            if (a[i] == mx) lastMax = i;
            if (lastMin >= 0 && lastMax >= 0) subCnt = (subCnt + min(lastMin, lastMax) + 1) % MOD;
        }
        ll waysMin = (modpow(2, cmin) - 1 + MOD) % MOD;
        ll waysMax = (modpow(2, cmax) - 1 + MOD) % MOD;
        ll freeWays = modpow(2, N - cmin - cmax);
        ll subseqCnt = waysMin * waysMax % MOD * freeWays % MOD;
        printf("%lld %lld\n", subCnt, subseqCnt);
    }
    return 0;
}
