#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, d;
        cin >> n >> d;
        vector<pair<long long,int>> buildings(n);
        for (int i = 0; i < n; i++) {
            long long h; cin >> h;
            buildings[i] = {h, i};
        }
        vector<pair<long long,int>> queries(d);
        for (int i = 0; i < d; i++) {
            long long t; cin >> t;
            queries[i] = {t, i};
        }
        sort(buildings.begin(), buildings.end(), [](const auto& a, const auto& b) {
            return a.first > b.first;
        });
        sort(queries.begin(), queries.end(), [](const auto& a, const auto& b) {
            return a.first > b.first;
        });
        vector<unsigned char> active(n, 0);
        vector<int> ans(d, 0);
        long long comps = 0;
        int bi = 0;
        for (auto &q : queries) {
            long long t = q.first;
            while (bi < n && buildings[bi].first > t) {
                int idx = buildings[bi].second;
                int left = (idx > 0 && active[idx-1]) ? 1 : 0;
                int right = (idx + 1 < n && active[idx+1]) ? 1 : 0;
                comps += 1 - left - right;
                active[idx] = 1;
                bi++;
            }
            ans[q.second] = (int)comps;
        }
        for (int i = 0; i < d; i++) {
            if (i) cout << ' ';
            cout << ans[i];
        }
        cout << '\n';
    }
    return 0;
}
