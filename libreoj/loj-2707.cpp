#include <bits/stdc++.h>
using namespace std;

// LOJ 2707 / BalticOI 2015 Day2 "Tug of War"
// Players are edges between left positions 1..n and right positions 1..n
// (offset by n). Assigning a player to a side = assigning its edge to that
// endpoint. Every position must receive exactly one player, so every connected
// component must have #edges == #vertices (unicyclic).
//
// Peel leaves: a leaf's only remaining edge is forced to be assigned to the
// leaf; this fixes all tree-edge contributions to (left sum - right sum).
// What remains in each component is an even cycle, with exactly two valid
// assignments. Flipping the cycle assignment flips every cycle edge's side,
// so the cycle contributes either +d or -d to the difference.
// Finally each component gives a sign choice for |d|; subset-sum via bitset
// checks whether |base + signed_sum| <= k.

struct DSU {
    vector<int> p, sz;
    DSU(int n = 0) { init(n); }
    void init(int n) {
        p.resize(n); sz.assign(n, 1);
        for (int i = 0; i < n; ++i) p[i] = i;
    }
    int find(int x) {
        while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; }
        return x;
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a; sz[a] += sz[b];
    }
};

struct Edge { int u, v, w; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;
    const int V = 2 * n, E = 2 * n;
    vector<Edge> edges(E);
    vector<vector<pair<int,int> > > adj(V);
    DSU dsu(V);
    for (int i = 0; i < E; ++i) {
        int l, r, s;
        cin >> l >> r >> s;
        --l; --r;
        int u = l, v = n + r;
        edges[i] = {u, v, s};
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
        dsu.unite(u, v);
    }

    // Each connected component must have exactly as many edges as vertices.
    vector<int> verts(V, 0), ecnt(V, 0);
    for (int v = 0; v < V; ++v) ++verts[dsu.find(v)];
    for (int i = 0; i < E; ++i) ++ecnt[dsu.find(edges[i].u)];
    for (int v = 0; v < V; ++v) {
        if (dsu.find(v) == v) {
            if (verts[v] != ecnt[v]) { cout << "NO\n"; return 0; }
        }
    }

    // Peel leaves. Each peeled edge is forced to be assigned to the leaf u.
    vector<int> deg(V);
    queue<int> q;
    vector<char> removedV(V, 0), removedE(E, 0);
    for (int v = 0; v < V; ++v) {
        deg[v] = (int)adj[v].size();
        if (deg[v] == 1) q.push(v);
    }
    long long base = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (removedV[u] || deg[u] != 1) continue;
        int pe = -1;
        for (auto &pr : adj[u]) {
            if (!removedE[pr.second]) { pe = pr.second; break; }
        }
        if (pe == -1) continue;
        removedV[u] = 1;
        removedE[pe] = 1;
        if (u < n) base += edges[pe].w;
        else base -= edges[pe].w;
        int other = (edges[pe].u == u ? edges[pe].v : edges[pe].u);
        deg[u] = 0;
        --deg[other];
        if (deg[other] == 1) q.push(other);
    }

    // Remaining active edges form disjoint even cycles. One traversal per
    // component computes d for one of the two alternating assignments.
    vector<char> visE(E, 0);
    vector<int> absD;
    long long sumD = 0;
    int maxD = 0;
    for (int e0 = 0; e0 < E; ++e0) {
        if (removedE[e0] || visE[e0]) continue;
        int startV = edges[e0].u;
        int curV = startV, curE = e0;
        long long d = 0;
        do {
            visE[curE] = 1;
            if (curV < n) d += edges[curE].w;
            else d -= edges[curE].w;
            int nxtV = (edges[curE].u == curV ? edges[curE].v : edges[curE].u);
            int nxtE = -1;
            for (auto &pr : adj[nxtV]) {
                if (!removedE[pr.second] && pr.second != curE) { nxtE = pr.second; break; }
            }
            if (nxtE == -1) { cout << "NO\n"; return 0; } // defensive; cannot happen
            curV = nxtV; curE = nxtE;
        } while (!(curV == startV && curE == e0));
        int D = (int)llabs(d);
        if (D > 0) { absD.push_back(D); sumD += D; maxD = max(maxD, D); }
    }

    // Subset sum over component choices: total = base + sumD - 2*sum(flipped)
    // (or equivalently base + 2*X - sumD for chosen-plus subset X).
    // Fixed upper bound: total strength <= 2n*20 <= 1,200,000.
    static bitset<1200005> bs;
    bs.reset();
    bs[0] = 1;
    vector<int> freq(maxD + 1, 0);
    for (int d : absD) ++freq[d];
    for (int v = 1; v <= maxD; ++v) {
        int rem = freq[v];
        for (int take = 1; rem > 0; take <<= 1) {
            int t = min(take, rem);
            bs |= (bs << (v * t));
            rem -= t;
        }
    }
    // Check |base + 2*X - sumD| <= k for achievable subset sum X.
    long long need = sumD - base;
    // X must lie in [(need-k)/2, (need+k)/2].
    long long lo = need - k, hi = need + k;
    // iterate over achievable X; max X = sumD <=1.2e6, fine.
    for (int x = 0; x <= sumD; ++x) {
        if (!bs[x]) continue;
        long long val = base + 2LL * x - sumD;
        if (llabs(val) <= k) { cout << "YES\n"; return 0; }
    }
    cout << "NO\n";
    return 0;
}
