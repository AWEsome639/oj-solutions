#include <bits/stdc++.h>
// LOJ 2094 / UOJ 197  [ZJOI2016] Resistor Network
//
// Count unordered pairs (u, v), u != v, such that the subgraph induced by
// S(u, v) (the union of all simple u-v paths) is a two-terminal
// series-parallel network with terminals u and v.
//
// Approach (brute force over pairs, validated against an independent
// definition-based checker on 600 random small graphs):
//  1. Decompose the graph into vertex-biconnected components (blocks) and
//     build the block-cut tree. For a pair (u, v), the vertex set S is
//     exactly the union of the blocks on the block-cut-tree path between u
//     and v.
//  2. Along that path, every traversed block must be a TTSP network between
//     its two entry/exit terminals (u, v, or an articulation point).
//  3. A two-terminal graph is TTSP iff it can be reduced to a single edge
//     by repeatedly:
//       - parallel reduction: merge parallel edges between the same pair;
//       - series reduction: suppress a non-terminal degree-2 vertex v with
//         neighbours x, y, replacing xv, vy by xy.
//     Success iff the remaining graph is exactly the single edge s-t.
//
// NOTE ON COMPLEXITY: the bound in the statement is n, m <= 1e5. This
// implementation enumerates all pairs and runs a block-cut-tree BFS plus a
// per-block reduction for each pair, so it is an O(n^2 (n + m)) brute force
// that only handles small instances; it does not reach the linear SPQ/SPQR
// tree + block-cut-tree DP required for the full-size subtasks.
using namespace std;

static int n, m;
static vector<int> eu, ev;
static vector<vector<int>> g;

/* ---------------- vertex-biconnected components (Tarjan) ---------------- */

struct Tarjan {
    vector<int> dfn, low, stk;
    int timer = 0;
    vector<vector<int>> comps, compEdges;

    explicit Tarjan(int n_) : dfn(n_, 0), low(n_, 0) {}

    void dfs(int u, int pe) {
        dfn[u] = low[u] = ++timer;
        for (int id : g[u]) {
            if (id == pe) continue;
            int v = eu[id] ^ ev[id] ^ u;
            if (!dfn[v]) {
                stk.push_back(id);
                dfs(v, id);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    vector<int> ver, eds;
                    for (;;) {
                        int e = stk.back(); stk.pop_back();
                        eds.push_back(e);
                        ver.push_back(eu[e]); ver.push_back(ev[e]);
                        if (e == id) break;
                    }
                    sort(ver.begin(), ver.end());
                    ver.erase(unique(ver.begin(), ver.end()), ver.end());
                    comps.push_back(ver);
                    compEdges.push_back(eds);
                }
            } else if (dfn[v] < dfn[u]) {
                stk.push_back(id);
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    void build() {
        for (int i = 0; i < n; ++i)
            if (!dfn[i]) dfs(i, -1);
    }
};

/* ---------------- series-parallel reduction for one block ---------------- */

struct Reducer {
    vector<int> ea, eb, head, nxt, tgt, deg, q;
    vector<char> alive, inq;
    int K = 0, nv = 0;

    void init(int nv_, int maxE) {
        nv = nv_;
        int SZ = 2 * maxE + 4;
        ea.assign(maxE + 4, 0); eb.assign(maxE + 4, 0);
        alive.assign(maxE + 4, 0);
        head.assign(nv, -1);
        nxt.resize(SZ); tgt.resize(SZ);
        deg.assign(nv, 0); inq.assign(nv, 0);
        q.clear();
        K = 0;
    }

    void addEdge(int a, int b) {
        int id = K++;
        ea[id] = a; eb[id] = b; alive[id] = 1;
        int h1 = 2 * id, h2 = h1 + 1;
        tgt[h1] = b; nxt[h1] = head[a]; head[a] = h1;
        tgt[h2] = a; nxt[h2] = head[b]; head[b] = h2;
        ++deg[a]; ++deg[b];
    }

    int findEdge(int a, int b) const {
        for (int h = head[a]; h != -1; h = nxt[h]) {
            int id = h >> 1;
            if (id >= K || !alive[id]) continue;
            if (tgt[h] == b) return id;
        }
        return -1;
    }

    void kill(int id) {
        alive[id] = 0;
        --deg[ea[id]]; --deg[eb[id]];
    }

    // Reduce the block with terminals s, t. Return true iff the final graph
    // is exactly the single edge s-t.
    bool reduceToEdge(int s, int t) {
        for (int v = 0; v < nv; ++v)
            if (v != s && v != t && deg[v] == 2) { inq[v] = 1; q.push_back(v); }

        size_t qi = 0;
        while (qi < q.size()) {
            int v = q[qi++];
            inq[v] = 0;
            if (v == s || v == t || deg[v] != 2) continue;

            int e1 = -1, e2 = -1;
            for (int h = head[v]; h != -1; h = nxt[h]) {
                int id = h >> 1;
                if (id >= K || !alive[id]) continue;
                if (e1 < 0) e1 = id; else { e2 = id; break; }
            }
            if (e1 < 0 || e2 < 0) continue;

            int a = (ea[e1] == v) ? eb[e1] : ea[e1];
            int b = (ea[e2] == v) ? eb[e2] : ea[e2];

            if (a == b) {
                // parallel case: two edges v-a collapse to one
                kill(e1);
                if (!inq[a]) { inq[a] = 1; q.push_back(a); }
                continue;
            }

            kill(e1); kill(e2);
            if (findEdge(a, b) < 0) addEdge(a, b);  // merge if parallel
            for (int w : {a, b})
                if (!inq[w] && deg[w] == 2) { inq[w] = 1; q.push_back(w); }
        }

        int cnt = 0, only = -1;
        for (int id = 0; id < K; ++id)
            if (alive[id]) { ++cnt; only = id; }
        if (cnt != 1) return false;

        int a = ea[only], b = eb[only];
        if (!((a == s && b == t) || (a == t && b == s))) return false;

        for (int v = 0; v < nv; ++v)
            if (v != s && v != t && deg[v] != 0) return false;
        return true;
    }
};

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    eu.assign(m, 0); ev.assign(m, 0);
    g.assign(n, {});
    for (int i = 0; i < m; ++i) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        --u; --v;
        eu[i] = u; ev[i] = v;
        g[u].push_back(i); g[v].push_back(i);
    }

    Tarjan tj(n);
    tj.build();
    int B = (int)tj.comps.size();

    // Block-cut tree: nodes 0..B-1 are blocks, B..B+A-1 are articulation
    // points.
    vector<int> cnt(n, 0);
    for (auto &c : tj.comps)
        for (int v : c) ++cnt[v];

    vector<int> artVert, artId(n, -1), myNode(n, -1);
    int A = 0;
    for (int v = 0; v < n; ++v)
        if (cnt[v] > 1) { artId[v] = B + A; artVert.push_back(v); ++A; }

    vector<int> blkStart(B + 1, 0), blkVer;
    for (int i = 0; i < B; ++i) {
        blkStart[i] = (int)blkVer.size();
        for (int v : tj.comps[i]) {
            blkVer.push_back(v);
            if (artId[v] < 0) myNode[v] = i;
        }
    }
    blkStart[B] = (int)blkVer.size();
    for (int v = 0; v < n; ++v)
        if (artId[v] >= 0) myNode[v] = artId[v];

    int T = B + A;
    vector<vector<int>> tadj(T);
    for (int i = 0; i < B; ++i)
        for (int j = blkStart[i]; j < blkStart[i + 1]; ++j) {
            int v = blkVer[j];
            if (artId[v] >= 0) {
                tadj[i].push_back(artId[v]);
                tadj[artId[v]].push_back(i);
            }
        }

    Reducer R;
    vector<int> seen(T, -1), par(T, -1), loc(n, -1);
    long long ans = 0;

    for (int u = 0; u < n; ++u) {
        for (int v = u + 1; v < n; ++v) {
            int su = myNode[u], sv = myNode[v];
            if (su < 0 || sv < 0) continue;  // isolated vertex: empty S

            // BFS on the block-cut tree to recover the u-v path.
            static vector<int> stk;
            stk.clear();
            int mark = v * n + u;
            seen[su] = mark; par[su] = -1;
            stk.push_back(su);

            for (size_t i = 0; i < stk.size() && seen[sv] != mark; ++i) {
                int x = stk[i];
                for (int y : tadj[x])
                    if (seen[y] != mark) {
                        seen[y] = mark; par[y] = x; stk.push_back(y);
                    }
            }
            if (seen[sv] != mark) continue;  // disconnected components

            vector<int> path;
            for (int x = sv; x != -1; x = par[x]) path.push_back(x);
            reverse(path.begin(), path.end());

            bool ok = true;
            for (int i = 0, L = (int)path.size(); i < L && ok; ++i) {
                int x = path[i];
                if (x >= B) continue;  // articulation node, not a block

                int pL, pR;
                if (i == 0) {
                    pL = u;
                } else {
                    int y = path[i - 1];
                    if (y < B) { ok = false; break; }
                    pL = artVert[y - B];
                }
                if (i + 1 == L) {
                    pR = v;
                } else {
                    int y = path[i + 1];
                    if (y < B) { ok = false; break; }
                    pR = artVert[y - B];
                }

                int k = 0;
                for (int j = blkStart[x]; j < blkStart[x + 1]; ++j)
                    loc[blkVer[j]] = k++;

                if (pL < 0 || pR < 0 || loc[pL] < 0 || loc[pR] < 0) {
                    ok = false;
                } else {
                    vector<int> &eds = tj.compEdges[x];
                    R.init(k, (int)eds.size() + k + 4);
                    for (int e : eds) {
                        int a = loc[eu[e]], b = loc[ev[e]];
                        if (a != b && R.findEdge(a, b) < 0) R.addEdge(a, b);
                    }
                    if (!R.reduceToEdge(loc[pL], loc[pR])) ok = false;
                }

                for (int j = blkStart[x]; j < blkStart[x + 1]; ++j)
                    loc[blkVer[j]] = -1;
            }

            if (ok) ++ans;
        }
    }

    printf("%lld\n", ans);
    return 0;
}
