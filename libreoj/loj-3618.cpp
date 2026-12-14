#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<long long> bit;

void add(int i, long long v) {
    for (; i <= n; i += i & -i) bit[i] += v;
}

long long prefix(int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

struct Edge {
    int l, r, w;
};

struct Query {
    int l, r, id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    vector<int> a(n + 1), pos(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        pos[a[i]] = i;
    }
    vector<Edge> edges;
    for (int v = 1; v < n; ++v) {
        int p = pos[v], q = pos[v + 1];
        edges.push_back({min(p, q), max(p, q), abs(p - q)});
    }
    sort(edges.begin(), edges.end(), [](const Edge& x, const Edge& y) {
        return x.r < y.r;
    });
    vector<Query> qs(m);
    for (int i = 0; i < m; ++i) {
        cin >> qs[i].l >> qs[i].r;
        qs[i].id = i;
    }
    sort(qs.begin(), qs.end(), [](const Query& x, const Query& y) {
        return x.r < y.r;
    });
    bit.assign(n + 1, 0);
    vector<long long> ans(m);
    size_t e = 0;
    for (int i = 0; i < m; ++i) {
        while (e < edges.size() && edges[e].r <= qs[i].r) {
            add(edges[e].l, edges[e].w);
            ++e;
        }
        long long total = prefix(n);
        ans[qs[i].id] = total - prefix(qs[i].l - 1);
    }
    for (int i = 0; i < m; ++i) cout << ans[i] << "\n";
    return 0;
}
// Time: O((n + m) log n), Memory: O(n + m)
