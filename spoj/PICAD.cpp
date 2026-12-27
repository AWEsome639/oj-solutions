#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long p, k;
    while (cin >> p >> k) {
        int n;
        cin >> n;
        vector<pair<long long,long long>> iv(n);
        for (int i = 0; i < n; ++i) cin >> iv[i].first >> iv[i].second;
        vector<long long> xs;
        xs.push_back(p);
        xs.push_back(k);
        for (auto &e : iv) {
            if (e.first >= p && e.first <= k) xs.push_back(e.first);
            if (e.second >= p && e.second <= k) xs.push_back(e.second);
        }
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        int m = (int)xs.size();
        vector<int> diffP(m + 2, 0), diffO(m + 2, 0);
        for (auto &e : iv) {
            if (e.second < p || e.first > k) continue;
            long long l = max(e.first, p), r = min(e.second, k);
            int il = lower_bound(xs.begin(), xs.end(), l) - xs.begin();
            int ir = lower_bound(xs.begin(), xs.end(), r) - xs.begin();
            diffP[il] += 1;
            diffP[ir + 1] -= 1;
            diffO[il] += 1;
            diffO[ir] -= 1;
        }
        int cur = 0, mx = 0;
        vector<int> atPoint(m);
        for (int i = 0; i < m; ++i) {
            cur += diffP[i];
            atPoint[i] = cur;
            mx = max(mx, cur);
        }
        int mn;
        if (p == k) {
            mn = atPoint[0];
        } else {
            mn = INT_MAX;
            cur = 0;
            for (int i = 0; i < m - 1; ++i) {
                cur += diffO[i];
                mn = min(mn, cur);
            }
        }
        cout << mn << ' ' << mx << '\n';
    }
    return 0;
}
