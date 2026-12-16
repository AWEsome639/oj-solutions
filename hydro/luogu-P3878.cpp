#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// Meet in the middle:
// We must pick exactly k = n/2 coins for one part, the rest forms the other.
// Minimize |2*sum(picked) - total|.
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<ll> v(n);
        ll total = 0;
        for (int i = 0; i < n; i++) {
            scanf("%lld", &v[i]);
            total += v[i];
        }
        int k = n / 2;          // size of the smaller (or equal) part
        int m = n / 2;          // left half size
        int rn = n - m;         // right half size

        vector<vector<ll> > L(m + 1), R(rn + 1);
        for (int mask = 0; mask < (1 << m); mask++) {
            ll s = 0;
            int c = 0;
            for (int i = 0; i < m; i++) {
                if ((mask >> i) & 1) { s += v[i]; c++; }
            }
            L[c].push_back(s);
        }
        for (int mask = 0; mask < (1 << rn); mask++) {
            ll s = 0;
            int c = 0;
            for (int i = 0; i < rn; i++) {
                if ((mask >> i) & 1) { s += v[m + i]; c++; }
            }
            R[c].push_back(s);
        }
        for (int c = 0; c <= rn; c++) sort(R[c].begin(), R[c].end());

        ll best = -1;
        for (int a = 0; a <= m; a++) {
            int b = k - a;
            if (b < 0 || b > rn) continue;
            const vector<ll>& vec = R[b];
            if (L[a].empty() || vec.empty()) continue;
            for (size_t it = 0; it < L[a].size(); it++) {
                ll s = L[a][it];
                // want right sum closest to (total - 2*s) / 2
                ll c = total - 2 * s;
                ll target = (c >= 0) ? (c / 2) : (-((-c + 1) / 2));
                size_t lo = lower_bound(vec.begin(), vec.end(), target) - vec.begin();
                for (int d = -2; d <= 2; d++) {
                    long long idx = (long long)lo + d;
                    if (idx < 0 || idx >= (long long)vec.size()) continue;
                    ll diff = 2 * (s + vec[idx]) - total;
                    if (diff < 0) diff = -diff;
                    if (best < 0 || diff < best) best = diff;
                }
            }
        }
        printf("%lld\n", best);
    }
    return 0;
}
