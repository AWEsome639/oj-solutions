#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        unordered_map<string, int> id;
        id.reserve((size_t)N * 2 + 16);
        id.max_load_factor(0.7f);
        vector<int> parent, sz;
        parent.reserve((size_t)N * 2 + 16);
        sz.reserve((size_t)N * 2 + 16);
        auto getId = [&](const string &name) {
            auto it = id.find(name);
            if (it != id.end()) return it->second;
            int idx = (int)parent.size();
            id.emplace(name, idx);
            parent.push_back(idx);
            sz.push_back(1);
            return idx;
        };
        auto findRoot = [&](int x) {
            int r = x;
            while (parent[r] != r) r = parent[r];
            while (parent[x] != x) {
                int nx = parent[x];
                parent[x] = r;
                x = nx;
            }
            return r;
        };
        for (int i = 0; i < N; ++i) {
            string a, b;
            cin >> a >> b;
            int ia = getId(a);
            int ib = getId(b);
            int ra = findRoot(ia);
            int rb = findRoot(ib);
            if (ra != rb) {
                if (sz[ra] < sz[rb]) swap(ra, rb);
                parent[rb] = ra;
                sz[ra] += sz[rb];
            }
            cout << sz[ra] << '\n';
        }
    }
    return 0;
}
