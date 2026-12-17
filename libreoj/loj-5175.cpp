#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, sz;
    long long pairs;
    DSU(int n): p(n + 1), sz(n + 1, 1), pairs(0) {
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) {
        while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
        return x;
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        pairs += 1LL * sz[a] * sz[b];
        p[b] = a; sz[a] += sz[b];
    }
};

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n, q; cin >> n >> q;
    struct E { int u, v, a; long long m; };
    vector<E> es(n - 1);
    for (int i = 0; i < n - 1; i++) {
        cin >> es[i].u >> es[i].v >> es[i].m >> es[i].a;
    }
    sort(es.begin(), es.end(), [](const E &x, const E &y) { return x.m > y.m; });
    vector<pair<long long, int>> qs(q);
    for (int i = 0; i < q; i++) {
        cin >> qs[i].first; qs[i].second = i;
    }
    sort(qs.begin(), qs.end(), [](const pair<long long,int> &x, const pair<long long,int> &y) { return x.first > y.first; });
    DSU full(n), ns(n);
    vector<long long> ans(q);
    int ptr = 0;
    for (auto &qr : qs) {
        long long w = qr.first;
        while (ptr < n - 1 && es[ptr].m >= w) {
            full.unite(es[ptr].u, es[ptr].v);
            if (es[ptr].a == 0) ns.unite(es[ptr].u, es[ptr].v);
            ptr++;
        }
        ans[qr.second] = full.pairs - ns.pairs;
    }
    for (int i = 0; i < q; i++) cout << ans[i] << "\n";
    return 0;
}
// Time: O((n+q) alpha(n) + n log n + q log q), Memory: O(n+q)
