#include <bits/stdc++.h>
using namespace std;
struct DSU {
    vector<int> p;
    DSU(int n): p(n) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    void unite(int a, int b) { a = find(a); b = find(b); if (a != b) p[a] = b; }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<long long> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        DSU dsu(n);
        for (int k = 0; k < m; ++k) {
            int i, j;
            cin >> i >> j;
            dsu.unite(i - 1, j - 1);
        }
        vector<vector<int>> comp(n);
        for (int i = 0; i < n; ++i) comp[dsu.find(i)].push_back(i);
        for (int r = 0; r < n; ++r) {
            if (comp[r].empty()) continue;
            vector<long long> vals;
            vals.reserve(comp[r].size());
            for (int i : comp[r]) vals.push_back(a[i]);
            sort(vals.begin(), vals.end());
            for (size_t k = 0; k < comp[r].size(); ++k) a[comp[r][k]] = vals[k];
        }
        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << a[i];
        }
        cout << '\n';
    }
    return 0;
}
