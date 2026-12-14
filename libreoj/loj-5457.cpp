#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll N, R, U;
    scanf("%lld %lld %lld", &N, &R, &U);
    vector<ll> f(N + 1, 0);
    f[1] = 0;
    for (int n = 2; n <= N; n++) {
        ll best = LLONG_MAX;
        int hb = n / 2;
        int lo = 1, hi = hb, tstar = 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            ll A = (n - 2 * mid > 0) ? R + f[n - 2 * mid] : LLONG_MIN / 4;
            ll B = U + f[mid];
            if (A >= B) { tstar = mid; lo = mid + 1; }
            else hi = mid - 1;
        }
        for (int t = max(1, tstar - 1); t <= min(hb, tstar + 1); t++) {
            ll cand;
            if (n - 2 * t == 0) cand = U + f[t];
            else cand = max(R + f[n - 2 * t], U + f[t]);
            best = min(best, cand);
        }
        f[n] = best;
    }
    printf("%lld\n", f[N]);
    return 0;
}
// Time: O(N log N), Memory: O(N)
