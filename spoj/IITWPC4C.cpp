#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static inline ll keyOf(int x, int y) { return (ll)(x + 3000) * 100000LL + (y + 3000); }
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        vector<pair<int,int>> v;
        v.reserve(N);
        unordered_map<ll, int> present;
        present.reserve(N * 2 + 10);
        for (int i = 0; i < N; ++i) {
            int a, b;
            cin >> a >> b;
            if (a == 0 && b == 0) continue;
            v.push_back({a, b});
            present[keyOf(a, b)] = 1;
        }
        bool found = false;
        int n = (int)v.size();
        for (int i = 0; i < n && !found; ++i) {
            ll xi = v[i].first, yi = v[i].second;
            for (int j = i + 1; j < n && !found; ++j) {
                ll xj = v[j].first, yj = v[j].second;
                if (xi * yj - yi * xj == 0) continue;
                int tx[4] = {(int)(xi + xj), (int)(-xi - xj), (int)(xi - xj), (int)(-xi + xj)};
                int ty[4] = {(int)(yi + yj), (int)(-yi - yj), (int)(yi - yj), (int)(-yi + yj)};
                for (int k = 0; k < 4; ++k) {
                    if (present.find(keyOf(tx[k], ty[k])) != present.end()) {
                        found = true;
                        break;
                    }
                }
            }
        }
        cout << (found ? "YES\n" : "NO\n");
    }
    return 0;
}
