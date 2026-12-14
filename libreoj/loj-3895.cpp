#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<ll> h(n + 1), pref(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &h[i]);
        pref[i] = pref[i - 1] + h[i];
    }
    vector<pair<ll, int>> cur, nxt;
    ll ans = 0;
    for (int r = 1; r <= n; r++) {
        nxt.clear();
        nxt.push_back({h[r], r});
        for (size_t i = 0; i < cur.size(); i++) {
            ll g = gcdll(cur[i].first, h[r]);
            int l = cur[i].second;
            if (nxt.back().first == g) nxt.back().second = min(nxt.back().second, l);
            else nxt.push_back({g, l});
        }
        cur.swap(nxt);
        for (size_t i = 0; i < cur.size(); i++) {
            ll g = cur[i].first;
            int l = cur[i].second;
            if (r - l + 1 >= k) {
                ll sum = pref[r] - pref[l - 1];
                ans = max(ans, g * sum);
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(n log max h * log max h), Memory: O(n)
