#include <bits/stdc++.h>
using namespace std;
struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    void unite(int a, int b) { a = find(a); b = find(b); if (a == b) return; if (sz[a] < sz[b]) swap(a, b); p[b] = a; sz[a] += sz[b]; }
};
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        char sbuf[100005];
        scanf("%s", sbuf);
        string s = sbuf;
        int n = (int)s.size();
        int M;
        scanf("%d", &M);
        DSU dsu(n);
        for (int i = 0; i < M; ++i) {
            int u, v;
            scanf("%d %d", &u, &v);
            if (u >= 0 && u < n && v >= 0 && v < n) dsu.unite(u, v);
        }
        vector<vector<int>> groups(n);
        for (int i = 0; i < n; ++i) groups[dsu.find(i)].push_back(i);
        string res = s;
        for (int r = 0; r < n; ++r) {
            if (groups[r].empty()) continue;
            vector<char> chars;
            for (int idx : groups[r]) chars.push_back(s[idx]);
            sort(chars.begin(), chars.end());
            auto &idxs = groups[r];
            sort(idxs.begin(), idxs.end());
            for (size_t j = 0; j < idxs.size(); ++j) res[idxs[j]] = chars[j];
        }
        out += res;
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
