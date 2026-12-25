#include <bits/stdc++.h>
using namespace std;

// LOJ 6807 / THUPC 2022 preliminary "最小公倍树" (LCM Tree)
// Vertices are all integers in [L, R] (R <= 1e6, R-L <= 1e5).
// Complete graph edge weight w(u,v) = lcm(u,v).  Need the MST weight.
//
// Sparse candidate edges (public editorial): the weight is w(u,v)=u*v/gcd(u,v),
// so good edges have a large common divisor.  Enumerate each possible common
// divisor d = 1..(R-L+1): if two multiples of d lie in [L,R], their difference
// is at least d, so d <= R-L; larger d has at most one multiple and cannot
// yield an edge whose gcd-based saving matters beyond the star to L.
// For fixed d, let f be the smallest multiple of d in [L,R].  Connect f with
// every later multiple m of d in [L,R], weight lcm(f,m); also connect L with f
// (weight lcm(L,f)) to guarantee connectivity across divisors.
// The resulting O((R-L) log(R-L)) edges contain an MST; run Kruskal.
//
// Implementation details: all edge weights fit in long long (<=1e12); answer
// fits in long long (<=~1e17).  Edges stored as int u,v (actual vertex values,
// <=1e6) and long long w.  DSU indexed by value-L, size R-L+1 <= 100001.

struct Edge {
    int u, v;
    long long w;
    bool operator<(const Edge& other) const { return w < other.w; }
};

struct DSU {
    vector<int> p;
    vector<unsigned char> rk;
    DSU(int n = 0) { init(n); }
    void init(int n) {
        p.resize(n);
        rk.assign(n, 0);
        for (int i = 0; i < n; ++i) p[i] = i;
    }
    int find(int x) {
        while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
        return x;
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (rk[a] < rk[b]) swap(a, b);
        p[b] = a;
        if (rk[a] == rk[b]) ++rk[a];
        return true;
    }
};

static inline long long lcm_ll(long long a, long long b) {
    long long x = a, y = b;
    while (y) { long long t = x % y; x = y; y = t; }
    return a / x * b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int L, R;
    if (!(cin >> L >> R)) return 0;
    if (L == R) { cout << 0 << "\n"; return 0; }
    int n = R - L + 1;
    int Dmax = R - L + 1; // only divisors with potentially >=2 multiples
    vector<Edge> edges;
    edges.reserve((size_t)n * 14);
    auto addEdge = [&](int u, int v) {
        if (u == v) return;
        long long w = lcm_ll(u, v);
        edges.push_back({u, v, w});
    };
    for (int d = 1; d <= Dmax; ++d) {
        long long first = ((long long)L + d - 1) / d * d;
        if (first > R) continue;
        int f = (int)first;
        // Connect L with the first multiple f (if different).
        addEdge(L, f);
        // Connect every later multiple of d in [L,R] to f.
        for (long long m = first + d; m <= R; m += d) {
            addEdge(f, (int)m);
        }
    }
    sort(edges.begin(), edges.end());
    DSU dsu(n);
    long long ans = 0;
    int used = 0;
    for (const Edge& e : edges) {
        if (dsu.unite(e.u - L, e.v - L)) {
            ans += e.w;
            if (++used == n - 1) break;
        }
    }
    cout << ans << "\n";
    return 0;
}
