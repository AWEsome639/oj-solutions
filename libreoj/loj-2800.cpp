#include <bits/stdc++.h>
using namespace std;

// LOJ 2800 / CCC 2017 Senior T4 "Minimum Cost Flow"
// Initial active pipes are the first N-1 input edges (already a spanning tree).
// Each day replaces one active edge with one inactive edge.
// Minimize: first the final cost with the best single-edge discount,
// then the number of replaced edges (days).

struct DSU {
    vector<int> p, sz;
    DSU(int n = 0) { init(n); }
    void init(int n) {
        p.resize(n);
        sz.assign(n, 1);
        for (int i = 0; i < n; ++i) p[i] = i;
    }
    int find(int x) {
        while (p[x] != x) {
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
        return true;
    }
};

struct Edge {
    int u, v, w;
    bool initial;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    long long D;
    if (!(cin >> N >> M >> D)) return 0;
    vector<Edge> edges(M);
    for (int i = 0; i < M; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        --a; --b;
        edges[i] = {a, b, c, i < N - 1};
    }
    if (N == 1) { cout << 0 << '\n'; return 0; }

    // Prefer initial edges on equal weight to maximize kept initial edges
    // among equal-cost solutions.
    sort(edges.begin(), edges.end(), [](const Edge &x, const Edge &y) {
        if (x.w != y.w) return x.w < y.w;
        return x.initial > y.initial;
    });

    // 1) MST: weight W and bottleneck B = maximum edge weight in an MST.
    DSU dm(N);
    long long W = 0;
    int B = 0, chosen = 0;
    for (const Edge &e : edges) {
        if (dm.unite(e.u, e.v)) {
            W += e.w;
            B = e.w;
            if (++chosen == N - 1) break;
        }
    }

    // Case 1: D <= B. Every spanning tree has maximum edge >= B >= D,
    // so the discount is exactly D for every tree. Minimum-cost trees are
    // precisely MSTs. Maximize initial edges in an MST.
    if (D <= B) {
        DSU d(N);
        int initChosen = 0, cnt = 0;
        for (const Edge &e : edges) {
            if (d.unite(e.u, e.v)) {
                if (e.initial) ++initChosen;
                if (++cnt == N - 1) break;
            }
        }
        cout << (N - 1 - initChosen) << '\n';
        return 0;
    }

    // Case 2: D > B. An optimal final tree has the form F + e, where F is a
    // minimum-weight spanning 2-forest (weight W-B) and e connects its two
    // components with B <= w(e) <= D. (Any maximum edge <= D is discounted
    // completely to 0; max edge > D cannot be optimal.)
    //
    // Contract all edges of weight < B into supernodes. Inside each such
    // component we must use a minimum spanning forest; count the maximum
    // number of initial edges in it.
    DSU dlt(N);
    for (const Edge &e : edges) {
        if (e.w < B) dlt.unite(e.u, e.v);
    }
    vector<int> cid(N);
    for (int v = 0; v < N; ++v) cid[v] = dlt.find(v);
    int comps = 0;
    for (int v = 0; v < N; ++v) if (cid[v] == v) ++comps;

    DSU dbase(N);
    int baseInit = 0;
    for (const Edge &e : edges) {
        if (e.w >= B) break;
        if (dbase.unite(e.u, e.v) && e.initial) ++baseInit;
    }

    // Among weight-B edges between supernodes, build the graph of initial
    // edges. Let it have d I-components among the 'comps' supernodes.
    // Any spanning tree made of weight-B edges keeps at most comps-d initial
    // edges (spanning trees inside each I-component + d-1 noninitial B-edges).
    DSU di(N);
    for (const Edge &e : edges) {
        if (e.initial && e.w == B && cid[e.u] != cid[e.v]) {
            di.unite(cid[e.u], cid[e.v]);
        }
    }
    vector<char> seen(N, 0);
    int dnum = 0;
    for (int v = 0; v < N; ++v) {
        if (cid[v] == v) {
            int r = di.find(v);
            if (!seen[r]) { seen[r] = 1; ++dnum; }
        }
    }
    int maxInitialB = comps - dnum;

    // Can one extra initial edge e with B < w(e) <= D increase the number
    // of initial edges by 1? This is possible iff e joins two different
    // I-components of initial weight-B edges (then e can replace one of the
    // d-1 noninitial connecting B-edges).
    int gain = 0;
    for (const Edge &e : edges) {
        if (e.initial && e.w > B && (long long)e.w <= D && cid[e.u] != cid[e.v]) {
            if (di.find(cid[e.u]) != di.find(cid[e.v])) {
                gain = 1;
                break;
            }
        }
    }

    int maxInitial = baseInit + maxInitialB + gain;
    int days = (N - 1) - maxInitial;
    cout << days << '\n';
    return 0;
}
