#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<ll> pref(n + 1, 0);
        ll best = LLONG_MIN, cur = LLONG_MIN;
        for (int i = 1; i <= n; ++i) {
            ll x; scanf("%lld", &x);
            pref[i] = pref[i - 1] + x;
            if (i == 1) { cur = x; best = x; }
            else {
                cur = max(x, cur + x);
                best = max(best, cur);
            }
        }
        unordered_map<ll, ll> cnt;
        cnt.reserve((size_t)(n + 1) * 2);
        cnt.max_load_factor(0.7f);
        cnt[0] = 1;
        ll ways = 0;
        for (int j = 1; j <= n; ++j) {
            ll need = pref[j] - best;
            auto it = cnt.find(need);
            if (it != cnt.end()) ways += it->second;
            ++cnt[pref[j]];
        }
        printf("%lld %lld\n", best, ways);
    }
    return 0;
}
