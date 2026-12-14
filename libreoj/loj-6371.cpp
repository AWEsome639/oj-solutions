#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Plane {
    long double L, R;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; ll w;
    cin >> n >> w;
    vector<Plane> p(n);
    for (int i = 0; i < n; i++) {
        ll x, v;
        cin >> x >> v;
        p[i].L = (long double)(-x) / (long double)(v - w);
        p[i].R = (long double)(-x) / (long double)(v + w);
    }
    sort(p.begin(), p.end(), [](const Plane& a, const Plane& b) {
        if (a.L != b.L) return a.L < b.L;
        return a.R < b.R;
    });

    vector<long double> rs;
    for (auto& q : p) rs.push_back(q.R);
    sort(rs.begin(), rs.end());
    rs.erase(unique(rs.begin(), rs.end()), rs.end());
    int m = rs.size();
    vector<int> bit(m + 2, 0);
    auto add = [&](int idx) {
        for (++idx; idx <= m; idx += idx & -idx) bit[idx]++;
    };
    auto sum = [&](int idx) {
        int s = 0;
        for (++idx; idx > 0; idx -= idx & -idx) s += bit[idx];
        return s;
    };

    ll ans = 0;
    int processed = 0;
    int i = 0;
    while (i < n) {
        int j = i;
        while (j < n && p[j].L == p[i].L) j++;
        ll g = j - i;
        ans += g * (g - 1) / 2; // equal arrival at wind -w
        for (int k = i; k < j; k++) {
            int rank = lower_bound(rs.begin(), rs.end(), p[k].R) - rs.begin();
            // earlier groups: R >= current R
            ans += processed - sum(rank - 1);
        }
        for (int k = i; k < j; k++) {
            int rank = lower_bound(rs.begin(), rs.end(), p[k].R) - rs.begin();
            add(rank);
        }
        processed += g;
        i = j;
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(n log n), Memory: O(n)
