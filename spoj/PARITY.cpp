#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
struct Entry {
    ull x;
    uint64_t mask;
    uint8_t sz;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    bool multi = false;
    while (cin >> n >> k) {
        int m = -1;
        vector<ull> cols;
        ull target = 0;
        for (int i = 0; i < n; i++) {
            string s; int b;
            cin >> s >> b;
            if (m == -1) { m = (int)s.size(); cols.assign(m, 0); }
            for (int j = 0; j < m; j++) if (s[j] == '1') cols[j] |= (1ULL << i);
            if (b) target |= (1ULL << i);
        }
        int MAXS = min(5, min(k, m));
        vector<Entry> ent;
        // estimate count
        long double c = 1; long double est = 1;
        for (int i = 1; i <= MAXS; i++) { c = c * (m - i + 1) / i; est += c; }
        ent.reserve((size_t)est + 10);
        function<void(int,int,ull,uint64_t)> genR = [&](int start, int cnt, ull x, uint64_t mask) {
            ent.push_back({x, mask, (uint8_t)cnt});
            if (cnt == MAXS) return;
            for (int j = start; j < m; j++)
                genR(j + 1, cnt + 1, x ^ cols[j], mask | (1ULL << j));
        };
        genR(0, 0, 0, 0);
        sort(ent.begin(), ent.end(), [](const Entry& a, const Entry& b) {
            if (a.x != b.x) return a.x < b.x;
            return a.sz < b.sz;
        });
        size_t w = 0;
        for (size_t i = 0; i < ent.size();) {
            ent[w++] = ent[i];
            ull xx = ent[i].x;
            size_t j = i + 1;
            while (j < ent.size() && ent[j].x == xx) j++;
            i = j;
        }
        ent.resize(w);
        bool found = false;
        uint64_t solMask = 0;
        function<void(int,int,ull,uint64_t)> dfsL = [&](int start, int cnt, ull x, uint64_t mask) {
            if (found) return;
            ull need = target ^ x;
            auto it = lower_bound(ent.begin(), ent.end(), need, [](const Entry& a, ull v) { return a.x < v; });
            if (it != ent.end() && it->x == need) {
                uint64_t sm = mask ^ it->mask;
                if (__builtin_popcountll(sm) <= k) {
                    found = true; solMask = sm; return;
                }
            }
            if (cnt == MAXS) return;
            for (int j = start; j < m; j++) {
                dfsL(j + 1, cnt + 1, x ^ cols[j], mask | (1ULL << j));
                if (found) return;
            }
        };
        dfsL(0, 0, 0, 0);
        multi = true;
        if (!found) {
            cout << -1 << '\n';
        } else {
            int sz = __builtin_popcountll(solMask);
            cout << sz << '\n';
            if (sz > 0) {
                bool first = true;
                for (int j = 0; j < m; j++) if ((solMask >> j) & 1ULL) {
                    if (!first) cout << ' ';
                    cout << j; first = false;
                }
                cout << '\n';
            }
        }
    }
    return 0;
}
