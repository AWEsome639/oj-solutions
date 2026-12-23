#include <bits/stdc++.h>
using namespace std;
struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
    }
};
struct Brick { long long x1, y1, x2, y2; };
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<Brick> b(N);
    unordered_map<long long, vector<int>> topAt, bottomAt;
    topAt.reserve(N * 2); bottomAt.reserve(N * 2);
    for (int i = 0; i < N; ++i) {
        scanf("%lld %lld %lld %lld", &b[i].x1, &b[i].y1, &b[i].x2, &b[i].y2);
        topAt[b[i].y2].push_back(i);
        bottomAt[b[i].y1].push_back(i);
    }
    DSU dsu(N);
    for (auto &kv : topAt) {
        auto it = bottomAt.find(kv.first);
        if (it == bottomAt.end()) continue;
        vector<int> tops = kv.second;
        vector<int> bots = it->second;
        sort(tops.begin(), tops.end(), [&](int a, int c) { return b[a].x1 < b[c].x1; });
        sort(bots.begin(), bots.end(), [&](int a, int c) { return b[a].x1 < b[c].x1; });
        size_t j = 0;
        for (int tid : tops) {
            while (j < bots.size() && b[bots[j]].x2 <= b[tid].x1) ++j;
            for (size_t k = j; k < bots.size() && b[bots[k]].x1 < b[tid].x2; ++k) {
                dsu.unite(tid, bots[k]);
            }
        }
    }
    int comps = 0;
    for (int i = 0; i < N; ++i) if (dsu.find(i) == i) ++comps;
    printf("%d\n", comps);
    return 0;
}
