#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll kth_root(ll n, int b) {
    if (b == 1) return n;
    ll lo = 1, hi = 1000000000LL, ans = 1;
    while (lo <= hi) {
        ll mid = (lo + hi) / 2;
        __int128 pw = 1;
        bool ok = true;
        for (int i = 0; i < b; i++) {
            pw *= mid;
            if (pw > n) { ok = false; break; }
        }
        if (ok) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    return ans;
}

int main() {
    freopen("power.in", "r", stdin);
    freopen("power.out", "w", stdout);
    ll n;
    int k;
    scanf("%lld %d", &n, &k);
    if (k == 1) { printf("%lld\n", n); return 0; }
    int maxE = 0;
    while ((1LL << maxE) <= n) maxE++;
    maxE--;
    if (k > maxE) { printf("1\n"); return 0; }
    vector<ll> F(maxE + 2, 0), G(maxE + 2, 0);
    for (int e = 2; e <= maxE; e++) {
        F[e] = kth_root(n, e) - 1;
    }
    for (int e = maxE; e >= 2; e--) {
        G[e] = F[e];
        for (int m = 2; e * m <= maxE; m++) G[e] -= G[e * m];
    }
    ll ans = 1;
    for (int e = k; e <= maxE; e++) ans += G[e];
    printf("%lld\n", ans);
    return 0;
}
// Time: O(log^2 n), Memory: O(log n)
