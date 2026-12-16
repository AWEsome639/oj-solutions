#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static const ll NEG = (ll)-4e18;

int n, W;
vector<int> w, t;

/* Check whether ratio >= k/1000 is achievable.
   Value of a set: 1000*sum(t) - k*sum(w).
   We need sum(w) >= W and value >= 0. */
bool check(ll k) {
    vector<ll> dp(W + 1, NEG);
    dp[0] = 0;
    for (int i = 0; i < n; i++) {
        ll val = 1000LL * (ll)t[i] - k * (ll)w[i];
        int wi = w[i];
        if (wi > W) wi = W;              /* cap weight at W */
        for (int j = W; j >= 0; j--) {
            if (dp[j] == NEG) continue;
            int nj = j + wi;
            if (nj > W) nj = W;          /* saturate at W */
            ll cand = dp[j] + val;
            if (cand > dp[nj]) dp[nj] = cand;
        }
    }
    return dp[W] >= 0;
}

int main() {
    scanf("%d %d", &n, &W);
    w.resize(n);
    t.resize(n);
    for (int i = 0; i < n; i++) scanf("%d %d", &w[i], &t[i]);

    /* Answer is floor(1000 * best ratio); ratio <= 1000 since t <= 1000, w >= 1.
       Find the largest k with check(k) true; that equals floor(1000 * ratio). */
    ll lo = 0, hi = 1000000LL;
    while (lo < hi) {
        ll mid = lo + (hi - lo + 1) / 2;
        if (check(mid)) lo = mid;
        else hi = mid - 1;
    }
    printf("%lld\n", lo);
    return 0;
}
